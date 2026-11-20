#include "RmlUi_Renderer_DX9.h"
#include "RmlUi_DX9/ShadersCompiled.h"
#include "RmlUi_DX9/shared.h"
#include <RmlUi/Core.h>

RMLUI_RTTI_Define(RenderInterface_DX9::CompiledFilter)
    RMLUI_RTTI_Define(RenderInterface_DX9::CompiledFilter_MaskImage)
        RMLUI_RTTI_Define(RenderInterface_DX9::CompiledFilter_Passthrough)
            RMLUI_RTTI_Define(RenderInterface_DX9::CompiledFilter_ColorMatrix)
                RMLUI_RTTI_Define(RenderInterface_DX9::CompiledFilter_Blur)
                    RMLUI_RTTI_Define(RenderInterface_DX9::CompiledFilter_DropShadow)

                        RMLUI_RTTI_Define(RenderInterface_DX9::CompiledShader)
                            RMLUI_RTTI_Define(RenderInterface_DX9::CompiledShader_Gradient)
                                RMLUI_RTTI_Define(RenderInterface_DX9::CompiledShader_Shader)

    // TODO: MSAA

    // TODO: move to some helpers idk
    static Rml::Colourf ConvertToColorf(Rml::ColourbPremultiplied c0) {
    Rml::Colourf result;
    for (int i = 0; i < 4; i++)
        result[i] = (1.f / 255.f) * float(c0[i]);
    return result;
}

static void SigmaToParameters(const float desired_sigma, int& out_pass_level, float& out_sigma) {
    constexpr int max_num_passes = 10;
    static_assert(max_num_passes < 31, "");
    constexpr float max_single_pass_sigma = 3.0f;
    out_pass_level =
        Rml::Math::Clamp(Rml::Math::Log2(int(desired_sigma * (2.f / max_single_pass_sigma))),
                         0,
                         max_num_passes);
    out_sigma =
        Rml::Math::Clamp(desired_sigma / float(1 << out_pass_level), 0.0f, max_single_pass_sigma);
}

static Rml::Rectanglef CalcTexCoordLimits(Rml::Rectanglei rectangle,
                                          Rml::Vector2i framebuffer_size) {
    // Offset by half-texel values so that texture lookups are clamped to fragment centers, thereby avoiding color
    // bleeding from neighboring texels due to bilinear interpolation.
    const Rml::Vector2f min =
        (Rml::Vector2f(rectangle.p0) + Rml::Vector2f(0.5f)) / Rml::Vector2f(framebuffer_size);
    const Rml::Vector2f max =
        (Rml::Vector2f(rectangle.p1) - Rml::Vector2f(0.5f)) / Rml::Vector2f(framebuffer_size);

    return Rml::Rectanglef::FromCorners(min, max);
}

static BlurWeightsArray CalcBlurWeights(float sigma) {
    float normalization = 0.0f;
    BlurWeightsArray weights;
    for (int i = 0; i < BLUR_NUM_WEIGHTS; i++) {
        if (Rml::Math::Absolute(sigma) < 0.1f)
            weights[i] = float(i == 0);
        else
            weights[i] = Rml::Math::Exp(-float(i * i) / (2.0f * sigma * sigma)) /
                         (Rml::Math::SquareRoot(2.f * Rml::Math::RMLUI_PI) * sigma);

        normalization += (i == 0 ? 1.f : 2.0f) * weights[i];
    }
    for (int i = 0; i < BLUR_NUM_WEIGHTS; i++)
        weights[i] /= normalization;
    return weights;
}

const GUID WKPDID_D3DDebugObjectName = {
    0x429b8c22,
    0x9188,
    0x4b0c,
    {0x87, 0x42, 0xac, 0xb0, 0xbf, 0x85, 0xc2, 0x00}
};

#define D3D_SET_OBJECT_NAME(object, fmt, ...)                                             \
    {                                                                                     \
        char buffer[1024] = {0};                                                          \
        snprintf(buffer, 1024, "" fmt "\n", __VA_ARGS__);                                 \
        (object)->SetPrivateData(WKPDID_D3DDebugObjectName, buffer, lstrlenA(buffer), 0); \
    }

#define D3DCOLORWRITEENABLE_ALL                                                      \
    D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE | \
        D3DCOLORWRITEENABLE_ALPHA
#define D3DCOLOR_BLACK D3DCOLOR_ARGB(0, 0, 0, 0)

struct DX9Vertex {
    Rml::Vector2f position;
    D3DCOLOR colour;
    Rml::Vector2f tex_coord;
};

static const D3DVERTEXELEMENT9 vertex_element_position =  //
    {0,
     offsetof(DX9Vertex, position),
     D3DDECLTYPE_FLOAT2,
     D3DDECLMETHOD_DEFAULT,
     D3DDECLUSAGE_POSITION,
     0};
static const D3DVERTEXELEMENT9 vertex_element_colour =  //
    {0,
     offsetof(DX9Vertex, colour),
     D3DDECLTYPE_D3DCOLOR,
     D3DDECLMETHOD_DEFAULT,
     D3DDECLUSAGE_COLOR,
     0};
static const D3DVERTEXELEMENT9 vertex_element_tex_coord =  //
    {0,
     offsetof(DX9Vertex, tex_coord),
     D3DDECLTYPE_FLOAT2,
     D3DDECLMETHOD_DEFAULT,
     D3DDECLUSAGE_TEXCOORD,
     0};

struct VertexShaderDefinition {
    VertexShaderId id;
    Rml::Span<const uint8_t> bytecode;
    const Rml::Vector<D3DVERTEXELEMENT9> vertex_declaration;

    const char* debug_name;
};

struct PixelShaderDefinition {
    PixelShaderId id;
    Rml::Span<const uint8_t> bytecode;

    const char* debug_name;
};

#define DEFINE_VERTEX_SHADER(ENUM_MEMBER_NAME, SHADER_NAME, ...)            \
    {                                                                       \
        VertexShaderId::ENUM_MEMBER_NAME,                                   \
        {shader_vertex_##SHADER_NAME, sizeof(shader_vertex_##SHADER_NAME)}, \
        __VA_ARGS__,                                                        \
        #SHADER_NAME,                                                       \
}

#define DEFINE_PIXEL_SHADER(ENUM_MEMBER_NAME, SHADER_NAME)                \
    {                                                                     \
        PixelShaderId::ENUM_MEMBER_NAME,                                  \
        {shader_pixel_##SHADER_NAME, sizeof(shader_pixel_##SHADER_NAME)}, \
        #SHADER_NAME,                                                     \
    }

static const VertexShaderDefinition vertex_shader_definitions[] = {
    DEFINE_VERTEX_SHADER(
        Main,
        main,
        {vertex_element_position, vertex_element_colour, vertex_element_tex_coord}),
    DEFINE_VERTEX_SHADER(Passthrough,
                         passthrough,
                         {vertex_element_position, vertex_element_tex_coord}),
    DEFINE_VERTEX_SHADER(Blur, blur, {vertex_element_position, vertex_element_tex_coord}),
};

static const PixelShaderDefinition pixel_shader_definitions[] = {
    DEFINE_PIXEL_SHADER(Color, color),
    DEFINE_PIXEL_SHADER(Texture, texture),
    DEFINE_PIXEL_SHADER(Passthrough, passthrough),
    DEFINE_PIXEL_SHADER(Gradient, gradient),
    DEFINE_PIXEL_SHADER(Creation, creation),
    DEFINE_PIXEL_SHADER(BlendMask, blend_mask),
    DEFINE_PIXEL_SHADER(ColorMatrix, color_matrix),
    DEFINE_PIXEL_SHADER(Blur, blur),
    DEFINE_PIXEL_SHADER(DropShadow, drop_shadow),
};

#pragma region Vertex Shaders
void RenderInterface_DX9::UseVertexShader_Main(Rml::Vector2f translation) {
    device->SetVertexShader(vertex_shaders[VertexShaderId::Main].Get());
    device->SetVertexDeclaration(vertex_declarations[VertexShaderId::Main].Get());

    if (std::is_same_v<Rml::Matrix4f, Rml::ColumnMajorMatrix4f>)
        device->SetVertexShaderConstantF(0, transform.data(), 4);
    else if (std::is_same_v<Rml::Matrix4f, Rml::RowMajorMatrix4f>)
        device->SetVertexShaderConstantF(0, transform.Transpose().data(), 4);

    device->SetVertexShaderConstantF(4, translation, 1);
}

void RenderInterface_DX9::UseVertexShader_Passthrough() {
    device->SetVertexShader(vertex_shaders[VertexShaderId::Passthrough].Get());
    device->SetVertexDeclaration(vertex_declarations[VertexShaderId::Passthrough].Get());
}

void RenderInterface_DX9::UseVertexShader_Blur() {
    device->SetVertexShader(vertex_shaders[VertexShaderId::Blur].Get());
    device->SetVertexDeclaration(vertex_declarations[VertexShaderId::Blur].Get());
}
#pragma endregion

#pragma region Pixel Shaders
void RenderInterface_DX9::UsePixelShader_Color() {
    device->SetPixelShader(pixel_shaders[PixelShaderId::Color].Get());
}

void RenderInterface_DX9::UsePixelShader_Texture(std::optional<IDirect3DBaseTexture9*> texture) {
    device->SetPixelShader(pixel_shaders[PixelShaderId::Texture].Get());

    if (texture.has_value())
        device->SetTexture(0, texture.value());
}

void RenderInterface_DX9::UsePixelShader_Passthrough(
    std::optional<IDirect3DBaseTexture9*> texture) {
    device->SetPixelShader(pixel_shaders[PixelShaderId::Passthrough].Get());

    if (texture.has_value())
        device->SetTexture(0, texture.value());
}

void RenderInterface_DX9::UsePixelShader_Gradient(CompiledShader_Gradient& data) {
    device->SetPixelShader(pixel_shaders[PixelShaderId::Gradient].Get());

    int reg = 0;

    for (int i = 0; i < static_cast<int>(data.stop_colors.size()); i++)
        device->SetPixelShaderConstantF(reg++, data.stop_colors[i], 1);

    reg = MAX_NUM_STOPS;

    for (int i = 0; i < static_cast<int>(data.stop_colors.size()); i++)
        device->SetPixelShaderConstantF(reg++, &data.stop_positions[i], 1);

    reg = MAX_NUM_STOPS + MAX_NUM_STOPS;

    device->SetPixelShaderConstantF(reg++, data.p, 1);
    device->SetPixelShaderConstantF(reg++, data.v, 1);

    // TODO: do this for every shader constant binding where underlying data is less than vector4
    const float gradient_function[4] = {static_cast<float>(data.gradient_function), 0, 0, 0};
    device->SetPixelShaderConstantF(reg++, gradient_function, 1);

    const float num_stops[4] = {static_cast<float>(data.stop_colors.size()), 0, 0, 0};
    device->SetPixelShaderConstantF(reg++, num_stops, 1);
}

void RenderInterface_DX9::UsePixelShader_BlendMask(IDirect3DBaseTexture9* texture,
                                                   IDirect3DBaseTexture9* mask) {
    device->SetPixelShader(pixel_shaders[PixelShaderId::BlendMask].Get());

    device->SetTexture(0, texture);
    device->SetTexture(1, mask);
}

void RenderInterface_DX9::UsePixelShader_ColorMatrix(IDirect3DBaseTexture9* texture,
                                                     const Rml::Matrix4f& color_matrix) {
    device->SetPixelShader(pixel_shaders[PixelShaderId::ColorMatrix].Get());

    device->SetTexture(0, texture);

    if (std::is_same_v<Rml::Matrix4f, Rml::ColumnMajorMatrix4f>)
        device->SetPixelShaderConstantF(0, color_matrix.data(), 4);
    else if (std::is_same_v<Rml::Matrix4f, Rml::RowMajorMatrix4f>)
        device->SetPixelShaderConstantF(0, color_matrix.Transpose().data(), 4);
}

void RenderInterface_DX9::UsePixelShader_Blur(Rml::Rectanglef tex_coord,
                                              const BlurWeightsArray& weights) {
    device->SetPixelShader(pixel_shaders[PixelShaderId::Blur].Get());

    device->SetPixelShaderConstantF(0, tex_coord.TopLeft(), 1);
    device->SetPixelShaderConstantF(1, tex_coord.BottomRight(), 1);

    for (size_t i = 0; i < BLUR_NUM_WEIGHTS; i++)
        device->SetPixelShaderConstantF(i + 2, &weights[i], 1);
}

void RenderInterface_DX9::UsePixelShader_DropShadow(IDirect3DBaseTexture9* texture,
                                                    Rml::Rectanglef tex_coord,
                                                    Rml::Colourf color) {
    device->SetPixelShader(pixel_shaders[PixelShaderId::DropShadow].Get());

    device->SetTexture(0, texture);

    device->SetPixelShaderConstantF(0, tex_coord.TopLeft(), 1);
    device->SetPixelShaderConstantF(1, tex_coord.BottomRight(), 1);
    device->SetPixelShaderConstantF(2, color, 1);
}
#pragma endregion

#pragma region Programs
void RenderInterface_DX9::UseProgram_Color(Rml::Vector2f translation) {
    UseVertexShader_Main(translation);
    UsePixelShader_Color();
}

void RenderInterface_DX9::UseProgram_Texture(std::optional<IDirect3DBaseTexture9*> texture,
                                             Rml::Vector2f translation) {
    UseVertexShader_Main(translation);
    UsePixelShader_Texture(texture);
}

void RenderInterface_DX9::UseProgram_Gradient(Rml::Vector2f translation,
                                              CompiledShader_Gradient& data) {
    UseVertexShader_Main(translation);
    UsePixelShader_Gradient(data);
}

void RenderInterface_DX9::UseProgram_Passthrough(std::optional<IDirect3DBaseTexture9*> texture) {
    UseVertexShader_Passthrough();
    UsePixelShader_Passthrough(texture);
}

void RenderInterface_DX9::UseProgram_ColorMatrix(IDirect3DBaseTexture9* texture,
                                                 const Rml::Matrix4f& color_matrix) {
    UseVertexShader_Passthrough();
    UsePixelShader_ColorMatrix(texture, color_matrix);
}

void RenderInterface_DX9::UseProgram_BlendMask(IDirect3DBaseTexture9* texture,
                                               IDirect3DBaseTexture9* mask) {
    UseVertexShader_Passthrough();
    UsePixelShader_BlendMask(texture, mask);
}

void RenderInterface_DX9::UseProgram_Blur(Rml::Rectanglef tex_coord,
                                          const BlurWeightsArray& weights) {
    UseVertexShader_Blur();
    UsePixelShader_Blur(tex_coord, weights);
}

void RenderInterface_DX9::UseProgram_DropShadow(IDirect3DBaseTexture9* texture,
                                                Rml::Rectanglef tex_coord,
                                                Rml::Colourf colour) {
    UseVertexShader_Passthrough();
    UsePixelShader_DropShadow(texture, tex_coord, colour);
}

void RenderInterface_DX9::UseProgram_Shader(Rml::Vector2f translation,
                                            PixelShaderId pixel_shader,
                                            Rml::Vector2f dimensions) {
    UseVertexShader_Main(translation);

    device->SetPixelShader(pixel_shaders[pixel_shader].Get());

    const float time = Rml::GetSystemInterface()->GetElapsedTime();
    device->SetPixelShaderConstantF(0, dimensions, 1);
    device->SetPixelShaderConstantF(1, &time, 1);
}
#pragma endregion

#pragma region Abstractions
RenderInterface_DX9::RenderTarget::RenderTarget(IDirect3DDevice9* device,
                                                Rml::Vector2i dimensions) {
    RMLUI_ASSERT(dimensions.x > 0 && dimensions.y > 0);

    device->CreateTexture(dimensions.x,
                          dimensions.y,
                          0,
                          D3DUSAGE_RENDERTARGET,
                          D3DFMT_A8R8G8B8,
                          D3DPOOL_DEFAULT,
                          &texture,
                          nullptr);
    texture->GetSurfaceLevel(0, &surface);
}
#pragma endregion

#pragma region RenderLayerStack
RenderInterface_DX9::RenderLayerStack::RenderLayerStack(RenderInterface_DX9* render_interface)
    : render_interface(render_interface) {
}

void RenderInterface_DX9::RenderLayerStack::Initialize() {
    int i = 0;
    for (auto& rt : fb_postprocess) {
        rt = RenderTarget{render_interface->device.Get(), render_interface->viewport};

        D3D_SET_OBJECT_NAME(rt.texture.Get(), "PostProcess #%d (texture)", i);
        D3D_SET_OBJECT_NAME(rt.surface.Get(), "PostProcess #%d (surface)", i);

        i++;
    }
}

RenderInterface_DX9::RenderLayerStack::~RenderLayerStack() {
}

void RenderInterface_DX9::RenderLayerStack::BeginFrame() {
    // ease of debug
    for (auto& rt : fb_postprocess) {
        render_interface->device->SetRenderTarget(0, rt.surface.Get());
        render_interface->device->Clear(0,
                                        nullptr,
                                        D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL,
                                        D3DCOLOR_BLACK,
                                        0,
                                        0);
    }

    for (auto& rt : fb_layers) {
        render_interface->device->SetRenderTarget(0, rt.surface.Get());
        render_interface->device->Clear(0,
                                        nullptr,
                                        D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL,
                                        D3DCOLOR_BLACK,
                                        0,
                                        0);
    }

    PushLayer();
}

void RenderInterface_DX9::RenderLayerStack::EndFrame() {
    PopLayer();
}

Rml::LayerHandle RenderInterface_DX9::RenderLayerStack::PushLayer() {
    RMLUI_ASSERT(layers_size <= static_cast<int>(fb_layers.size()));

    if (layers_size == static_cast<int>(fb_layers.size())) {
        fb_layers.push_back(
            RenderTarget{render_interface->device.Get(), render_interface->viewport});

        // All framebuffers should share a single stencil buffer.
        render_interface->device->GetDepthStencilSurface(&fb_layers.back().depth_stencil);

        D3D_SET_OBJECT_NAME(fb_layers.back().texture.Get(), "Layer #%d (texture)", layers_size);
        D3D_SET_OBJECT_NAME(fb_layers.back().surface.Get(), "Layer #%d (surface)", layers_size);
    }

    BEGIN_EVENT("Layer #%d", layers_size);

    layers_size += 1;

    return GetTopLayerHandle();
}

void RenderInterface_DX9::RenderLayerStack::PopLayer() {
    RMLUI_ASSERT(layers_size > 0);

    layers_size -= 1;

    END_EVENT;
}

const RenderInterface_DX9::RenderTarget& RenderInterface_DX9::RenderLayerStack::GetLayer(
    Rml::LayerHandle layer) const {
    RMLUI_ASSERT(static_cast<size_t>(layer) < static_cast<size_t>(layers_size));
    return fb_layers.at(layer);
}

const RenderInterface_DX9::RenderTarget& RenderInterface_DX9::RenderLayerStack::GetTopLayer()
    const {
    return GetLayer(GetTopLayerHandle());
}

Rml::LayerHandle RenderInterface_DX9::RenderLayerStack::GetTopLayerHandle() const {
    RMLUI_ASSERT(layers_size > 0);
    return layers_size - 1;
}

void RenderInterface_DX9::RenderLayerStack::SwapPostprocessPrimarySecondary() {
    std::swap(fb_postprocess[0], fb_postprocess[1]);
}
#pragma endregion

#pragma region RenderInterface
RenderInterface_DX9::RenderInterface_DX9(IDirect3DDevice9* device) : device(device) {
    device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &back_buffer);

    {
        Rml::Mesh mesh;
        Rml::Vector2f origin, dimensions;
        Rml::MeshUtilities::GenerateQuad(mesh,
                                         Rml::Vector2f(-1, 1),
                                         Rml::Vector2f(2, -2),
                                         {255, 0, 255});
        fullscreen_quad_geometry = CompileGeometry(mesh.vertices, mesh.indices);
    }

    for (auto& def : vertex_shader_definitions) {
        device->CreateVertexShader(reinterpret_cast<const DWORD*>(def.bytecode.data()),
                                   &vertex_shaders[def.id]);

        Rml::Vector<D3DVERTEXELEMENT9> vertex_declaration(def.vertex_declaration.size() + 1);
        vertex_declaration = def.vertex_declaration;
        vertex_declaration.push_back(D3DDECL_END());

        device->CreateVertexDeclaration(vertex_declaration.data(), &vertex_declarations[def.id]);
    }

    for (auto& def : pixel_shader_definitions) {
        device->CreatePixelShader(reinterpret_cast<const DWORD*>(def.bytecode.data()),
                                  &pixel_shaders[def.id]);
    }
}

RenderInterface_DX9::~RenderInterface_DX9() {
}

void RenderInterface_DX9::BeginFrame() {
    // device->BeginScene();

    device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    device->SetRenderState(D3DRS_LIGHTING, FALSE);

    device->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
    // device->SetRenderState(D3DRS_CLIPPING, FALSE);
    // device->SetRenderState(D3DRS_CLIPPLANEENABLE, 0);

    // stencil
    device->SetRenderState(D3DRS_STENCILMASK, -1);
    device->SetRenderState(D3DRS_STENCILWRITEMASK, -1);
    device->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_EQUAL);
    device->SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP);
    device->SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP);

    // blend
    device->SetRenderState(D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_ALL);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
    device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
    device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
    device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    device->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_ONE);
    device->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_INVSRCALPHA);

    // sampler
    for (int i = 0; i < 16; i++) {
        device->SetSamplerState(i, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState(i, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);

        device->SetSamplerState(i, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
        device->SetSamplerState(i, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
    }

    device->SetVertexShader(nullptr);
    device->SetPixelShader(nullptr);

    EnableScissorRegion(false);
    EnableClipMask(false);
    SetTransform(nullptr);

    // render_layers.BeginFrame();
    // device->SetRenderTarget(0, render_layers.GetTopLayer().surface.Get());
    // device->SetDepthStencilSurface(render_layers.GetTopLayer().depth_stencil.Get());
    // device->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_STENCIL, D3DCOLOR_BLACK, 0, 0);
}

void RenderInterface_DX9::EndFrame() {
    // auto& layer = render_layers.GetTopLayer();
    // device->StretchRect(layer.surface.Get(), nullptr, back_buffer.Get(), nullptr, D3DTEXF_POINT);

    // render_layers.EndFrame();

    // device->EndScene();
    // device->Present(NULL, NULL, NULL, NULL);
}

void RenderInterface_DX9::SetViewport(int width, int height) {
    width = Rml::Math::Max(width, 1);
    height = Rml::Math::Max(height, 1);

    if (width == viewport.x && height == viewport.y)
        return;

    viewport.x = width;
    viewport.y = height;

    projection = Rml::Matrix4f::ProjectOrtho(0, viewport.x, viewport.y, 0, -10000, 10000);

    // https://aras-p.info/blog/2016/04/08/solving-dx9-half-pixel-offset/
    // https://web.archive.org/web/20090812055103/http://www.sjbrown.co.uk/2003/05/01/fix-directx-rasterisation
    const float texel_offset[] = {-1.0f / viewport.x, 1.0f / viewport.y, 0.0f, 0.0f};
    device->SetVertexShaderConstantF(16, texel_offset, 1);

    D3DVIEWPORT9 d3d_viewport{static_cast<DWORD>(viewport.x),
                              static_cast<DWORD>(viewport.y),
                              0,
                              0,
                              0.0f,
                              1.0f};
    device->SetViewport(&d3d_viewport);

    render_layers.Initialize();
}

void RenderInterface_DX9::GetViewport(int& width, int& height) {
    width = viewport.x;
    height = viewport.y;
}

bool RenderInterface_DX9::CaptureScreen(int& out_width,
                                        int& out_height,
                                        int& out_num_components,
                                        Rml::UniquePtr<Rml::byte[]>& out_data) {
    out_data = {};

    ComPtr<IDirect3DSurface9> back_buffer;
    device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &back_buffer);

    D3DSURFACE_DESC desc;
    back_buffer->GetDesc(&desc);

    ComPtr<IDirect3DSurface9> surface;
    device->CreateOffscreenPlainSurface(desc.Width,
                                        desc.Height,
                                        desc.Format,
                                        D3DPOOL_SYSTEMMEM,
                                        &surface,
                                        nullptr);

    device->GetRenderTargetData(back_buffer.Get(), surface.Get());

    D3DLOCKED_RECT locked_rect;
    surface->LockRect(&locked_rect, NULL, D3DLOCK_READONLY);

    {
        const size_t num_components = 3;
        const size_t width = desc.Width;
        const size_t height = desc.Height;

        out_data.reset(new Rml::byte[width * height * num_components]);

        RMLUI_ASSERT(viewport.x == static_cast<int>(width) &&
                     viewport.y == static_cast<int>(height));

        for (int y = 0; y < viewport.y; y++) {
            for (int x = 0; x < viewport.x; x++) {
                int src_i = (y * locked_rect.Pitch) + (x * 4);                  // rgba
                int dst_i = ((viewport.y - y - 1) * viewport.x * 3) + (x * 3);  // rgb

                out_data[dst_i] = reinterpret_cast<Rml::byte*>(locked_rect.pBits)[src_i + 2];
                out_data[dst_i + 1] = reinterpret_cast<Rml::byte*>(locked_rect.pBits)[src_i + 1];
                out_data[dst_i + 2] = reinterpret_cast<Rml::byte*>(locked_rect.pBits)[src_i];
            }
        }

        out_width = static_cast<int>(width);
        out_height = static_cast<int>(height);
        out_num_components = num_components;
    }

    surface->UnlockRect();

    return true;
}
#pragma endregion

#pragma region Geometry
Rml::CompiledGeometryHandle RenderInterface_DX9::CompileGeometry(
    Rml::Span<const Rml::Vertex> vertices,
    Rml::Span<const int> indices) {
    CompiledGeometry* geometry = new CompiledGeometry();

    geometry->vertex_count = vertices.size();
    geometry->primitive_count = indices.size() / 3;

    {
        const size_t length = sizeof(DX9Vertex) * vertices.size();
        device->CreateVertexBuffer(length,
                                   D3DUSAGE_WRITEONLY,
                                   0,
                                   D3DPOOL_DEFAULT,
                                   &geometry->vertex_buffer,
                                   nullptr);

        DX9Vertex* vertex_buffer;
        geometry->vertex_buffer->Lock(0, 0, reinterpret_cast<void**>(&vertex_buffer), 0);
        // memcpy(vertex_buffer, vertices.data(), length);
        for (size_t i = 0; i < vertices.size(); i++) {
            const Rml::Vertex& vertex = vertices[i];
            DX9Vertex* dx9_vertex = &vertex_buffer[i];

            dx9_vertex->position = vertex.position;
            dx9_vertex->colour = D3DCOLOR_ARGB(vertex.colour.alpha,
                                               vertex.colour.red,
                                               vertex.colour.green,
                                               vertex.colour.blue);
            dx9_vertex->tex_coord = vertex.tex_coord;
        }
        geometry->vertex_buffer->Unlock();
    }

    {
        const size_t length = sizeof(int) * indices.size();
        device->CreateIndexBuffer(length,
                                  D3DUSAGE_WRITEONLY,
                                  D3DFMT_INDEX32,
                                  D3DPOOL_DEFAULT,
                                  &geometry->index_buffer,
                                  nullptr);

        int* index_buffer;
        geometry->index_buffer->Lock(0, 0, reinterpret_cast<void**>(&index_buffer), 0);
        memcpy(index_buffer, indices.data(), length);
        geometry->index_buffer->Unlock();
    }

    return reinterpret_cast<Rml::CompiledGeometryHandle>(geometry);
}

void RenderInterface_DX9::ReleaseGeometry(Rml::CompiledGeometryHandle geometry_handle) {
    CompiledGeometry* geometry = reinterpret_cast<CompiledGeometry*>(geometry_handle);
    delete geometry;
}

void RenderInterface_DX9::RenderGeometry(Rml::CompiledGeometryHandle geometry_handle,
                                         Rml::Vector2f translation,
                                         Rml::TextureHandle texture) {
    MARK_EVENT;

    CompiledGeometry* geometry = reinterpret_cast<CompiledGeometry*>(geometry_handle);

    device->SetStreamSource(0, geometry->vertex_buffer.Get(), 0, sizeof(Rml::Vertex));
    device->SetIndices(geometry->index_buffer.Get());

    if (texture == TexturePostprocess) {
        // Do nothing.
    } else if (texture) {
        if (texture != TextureEnableWithoutBinding)
            UseProgram_Texture(reinterpret_cast<IDirect3DTexture9*>(texture), translation);
        else
            UseProgram_Texture({}, translation);
    } else {
        UseProgram_Color(translation);
    }

    if (scissor_enabled) {
        RECT rect{scissor_region.Left(),
                  scissor_region.Top(),
                  scissor_region.Right(),
                  scissor_region.Bottom()};
        device->SetScissorRect(&rect);
    }

    device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,
                                 0,
                                 0,
                                 geometry->vertex_count,
                                 0,
                                 geometry->primitive_count);
}
#pragma endregion

#pragma region Texture
// Set to byte packing, or the compiler will expand our struct, which means it won't read correctly from file
#pragma pack(1)
struct TGAHeader {
    char idLength;
    char colourMapType;
    char dataType;
    short int colourMapOrigin;
    short int colourMapLength;
    char colourMapDepth;
    short int xOrigin;
    short int yOrigin;
    short int width;
    short int height;
    char bitsPerPixel;
    char imageDescriptor;
};
// Restore packing
#pragma pack()

Rml::TextureHandle RenderInterface_DX9::LoadTexture(Rml::Vector2i& texture_dimensions,
                                                    const Rml::String& source) {
    Rml::FileInterface* file_interface = Rml::GetFileInterface();
    Rml::FileHandle file_handle = file_interface->Open(source);
    if (!file_handle) {
        return false;
    }

    file_interface->Seek(file_handle, 0, SEEK_END);
    size_t buffer_size = file_interface->Tell(file_handle);
    file_interface->Seek(file_handle, 0, SEEK_SET);

    if (buffer_size <= sizeof(TGAHeader)) {
        Rml::Log::Message(
            Rml::Log::LT_ERROR,
            "Texture file size is smaller than TGAHeader, file is not a valid TGA image.");
        file_interface->Close(file_handle);
        return false;
    }

    using Rml::byte;
    Rml::UniquePtr<byte[]> buffer(new byte[buffer_size]);
    file_interface->Read(buffer.get(), buffer_size, file_handle);
    file_interface->Close(file_handle);

    TGAHeader header;
    memcpy(&header, buffer.get(), sizeof(TGAHeader));

    int color_mode = header.bitsPerPixel / 8;
    const size_t image_size = header.width * header.height * 4;  // We always make 32bit textures

    if (header.dataType != 2) {
        Rml::Log::Message(Rml::Log::LT_ERROR, "Only 24/32bit uncompressed TGAs are supported.");
        return false;
    }

    // Ensure we have at least 3 colors
    if (color_mode < 3) {
        Rml::Log::Message(Rml::Log::LT_ERROR, "Only 24 and 32bit textures are supported.");
        return false;
    }

    const byte* image_src = buffer.get() + sizeof(TGAHeader);
    Rml::UniquePtr<byte[]> image_dest_buffer(new byte[image_size]);
    byte* image_dest = image_dest_buffer.get();

    // Targa is BGR, swap to RGB, flip Y axis, and convert to premultiplied alpha.
    for (long y = 0; y < header.height; y++) {
        long read_index = y * header.width * color_mode;
        long write_index = ((header.imageDescriptor & 32) != 0)
                               ? read_index
                               : (header.height - y - 1) * header.width * 4;
        for (long x = 0; x < header.width; x++) {
            image_dest[write_index] = image_src[read_index + 2];
            image_dest[write_index + 1] = image_src[read_index + 1];
            image_dest[write_index + 2] = image_src[read_index];
            if (color_mode == 4) {
                const byte alpha = image_src[read_index + 3];
                for (size_t j = 0; j < 3; j++)
                    image_dest[write_index + j] = byte((image_dest[write_index + j] * alpha) / 255);
                image_dest[write_index + 3] = alpha;
            } else
                image_dest[write_index + 3] = 255;

            write_index += 4;
            read_index += color_mode;
        }
    }

    texture_dimensions.x = header.width;
    texture_dimensions.y = header.height;

    return GenerateTexture({image_dest, image_size}, texture_dimensions);
}

void RenderInterface_DX9::ReleaseTexture(Rml::TextureHandle texture_handle) {
    IDirect3DTexture9* texture = reinterpret_cast<IDirect3DTexture9*>(texture_handle);
    texture->Release();
}

Rml::TextureHandle RenderInterface_DX9::GenerateTexture(Rml::Span<const Rml::byte> source,
                                                        Rml::Vector2i source_dimensions) {
    IDirect3DTexture9* texture = nullptr;

    if (SUCCEEDED(device->CreateTexture(source_dimensions.x,
                                        source_dimensions.y,
                                        1,
                                        0,
                                        D3DFMT_A8R8G8B8,
                                        D3DPOOL_MANAGED,
                                        &texture,
                                        NULL))) {
        D3DLOCKED_RECT rect;
        texture->LockRect(0, &rect, NULL, 0);
        for (int y = 0; y < source_dimensions.y; ++y) {
            for (int x = 0; x < source_dimensions.x; ++x) {
                const Rml::byte* source_pixel =
                    source.begin() + (source_dimensions.x * 4 * y) + (x * 4);
                Rml::byte* destination_pixel = ((Rml::byte*)rect.pBits) + rect.Pitch * y + x * 4;

                destination_pixel[0] = source_pixel[2];
                destination_pixel[1] = source_pixel[1];
                destination_pixel[2] = source_pixel[0];
                destination_pixel[3] = source_pixel[3];
            }
        }
        texture->UnlockRect(0);
    } else {
        Rml::Log::Message(Rml::Log::LT_ERROR, "Failed to create texture");
        texture = nullptr;
    }

    return reinterpret_cast<Rml::TextureHandle>(texture);
}
#pragma endregion

#pragma region Scissor
void RenderInterface_DX9::EnableScissorRegion(bool enable) {
    device->SetRenderState(D3DRS_SCISSORTESTENABLE, enable);
    scissor_enabled = enable;
}

void RenderInterface_DX9::SetScissorRegion(Rml::Rectanglei region) {
    // SetRenderTarget resets device's scissor rect and viewport (is this even documented? found out by debugging dxvk, thanks doitsujin)
    scissor_region = region;
}
#pragma endregion

#pragma region ClipMask
void RenderInterface_DX9::EnableClipMask(bool enable) {
    device->SetRenderState(D3DRS_STENCILENABLE, enable);
}

void RenderInterface_DX9::RenderToClipMask(Rml::ClipMaskOperation operation,
                                           Rml::CompiledGeometryHandle geometry,
                                           Rml::Vector2f translation) {
    MARK_EVENT;

    using Rml::ClipMaskOperation;

    const bool clear_stencil =
        (operation == ClipMaskOperation::Set || operation == ClipMaskOperation::SetInverse);
    if (clear_stencil) {
        // @performance Increment the reference value instead of clearing each time.
        device->Clear(0, NULL, D3DCLEAR_STENCIL, D3DCOLOR_BLACK, 0, 0);
    }

    DWORD stencil_test_value = 0;
    device->GetRenderState(D3DRS_STENCILREF, &stencil_test_value);

    device->SetRenderState(D3DRS_COLORWRITEENABLE, 0);

    device->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS);
    device->SetRenderState(D3DRS_STENCILREF, 1);

    D3DSTENCILOP stencil_pass_op;

    switch (operation) {
        case ClipMaskOperation::Set: {
            stencil_pass_op = D3DSTENCILOP_REPLACE;
            stencil_test_value = 1;
        } break;
        case ClipMaskOperation::SetInverse: {
            stencil_pass_op = D3DSTENCILOP_REPLACE;
            stencil_test_value = 0;
        } break;
        case ClipMaskOperation::Intersect: {
            stencil_pass_op = D3DSTENCILOP_INCR;
            stencil_test_value += 1;
        } break;
    }

    device->SetRenderState(D3DRS_STENCILPASS, stencil_pass_op);

    RenderGeometry(geometry, translation, {});

    // Restore state
    // @performance Cache state so we don't toggle it unnecessarily.
    device->SetRenderState(D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_ALL);

    device->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_KEEP);

    device->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_EQUAL);
    device->SetRenderState(D3DRS_STENCILREF, stencil_test_value);
}
#pragma endregion

#pragma region Misc
void RenderInterface_DX9::SetTransform(const Rml::Matrix4f* transform) {
    if (transform)
        this->transform = projection * (*transform);
    else
        this->transform = projection;
}

void RenderInterface_DX9::DrawFullscreenQuad() {
    MARK_EVENT;

    RenderGeometry(fullscreen_quad_geometry, {}, RenderInterface_DX9::TexturePostprocess);
}

void RenderInterface_DX9::DrawFullscreenQuad(Rml::Vector2f uv_offset, Rml::Vector2f uv_scaling) {
    MARK_EVENT;

    Rml::Mesh mesh;
    Rml::MeshUtilities::GenerateQuad(mesh, Rml::Vector2f(-1, 1), Rml::Vector2f(2, -2), {});
    if (uv_offset != Rml::Vector2f() || uv_scaling != Rml::Vector2f(1.f)) {
        for (Rml::Vertex& vertex : mesh.vertices)
            vertex.tex_coord = (vertex.tex_coord * uv_scaling) + uv_offset;
    }
    const Rml::CompiledGeometryHandle geometry = CompileGeometry(mesh.vertices, mesh.indices);
    RenderGeometry(geometry, {}, RenderInterface_DX9::TexturePostprocess);
    ReleaseGeometry(geometry);
}
#pragma endregion

#pragma region Layers
Rml::LayerHandle RenderInterface_DX9::PushLayer() {
    const Rml::LayerHandle layer_handle = render_layers.PushLayer();
    auto& layer = render_layers.GetLayer(layer_handle);

    device->SetRenderTarget(0, layer.surface.Get());
    device->SetDepthStencilSurface(layer.depth_stencil.Get());
    device->Clear(0, nullptr, D3DCLEAR_TARGET, D3DCOLOR_BLACK, 0, 0);

    return layer_handle;
}

void RenderInterface_DX9::PopLayer() {
    render_layers.PopLayer();
    const auto& layer = render_layers.GetTopLayer();

    device->SetRenderTarget(0, layer.surface.Get());
    device->SetDepthStencilSurface(layer.depth_stencil.Get());
}

Rml::TextureHandle RenderInterface_DX9::SaveLayerAsTexture() {
    MARK_EVENT;

    RMLUI_ASSERT(scissor_region.Valid());

    BlitLayerToPostprocessPrimary(render_layers.GetTopLayerHandle());

    IDirect3DTexture9* texture = nullptr;

    // from dxvk:
    // D3D9Ex allows StretchRect to regular (non-RT) textures if it is a simple copy.
    // Yes, the rects have to be null. Even passing a rect that is the same size as the texture is invalid.
    device->CreateTexture(scissor_region.Width(),
                          scissor_region.Height(),
                          0,
                          D3DUSAGE_RENDERTARGET,
                          D3DFMT_A8R8G8B8,
                          D3DPOOL_DEFAULT,
                          &texture,
                          nullptr);

    ComPtr<IDirect3DSurface9> surface = nullptr;
    texture->GetSurfaceLevel(0, &surface);

    RECT source_rect{scissor_region.Left(),
                     scissor_region.Top(),
                     scissor_region.Right(),
                     scissor_region.Bottom()};
    RECT destination_rect{0, 0, scissor_region.Width(), scissor_region.Height()};

    auto& source = render_layers.GetPostprocessPrimary();
    device->StretchRect(source.surface.Get(),
                        &source_rect,
                        surface.Get(),
                        &destination_rect,
                        D3DTEXF_POINT);

    return reinterpret_cast<Rml::TextureHandle>(texture);
}

Rml::CompiledFilterHandle RenderInterface_DX9::SaveLayerAsMaskImage() {
    MARK_EVENT;

    BlitLayerToPostprocessPrimary(render_layers.GetTopLayerHandle());

    auto& source = render_layers.GetPostprocessPrimary();
    auto& destination = render_layers.GetBlendMask();

    device->SetRenderState(D3DRS_ALPHABLENDENABLE, false);
    device->StretchRect(source.surface.Get(),
                        nullptr,
                        destination.surface.Get(),
                        nullptr,
                        D3DTEXF_POINT);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, true);

    auto filter = new CompiledFilter_MaskImage();
    return reinterpret_cast<Rml::CompiledFilterHandle>(filter);
}

void RenderInterface_DX9::CompositeLayers(Rml::LayerHandle source_handle,
                                          Rml::LayerHandle destination_handle,
                                          Rml::BlendMode blend_mode,
                                          Rml::Span<const Rml::CompiledFilterHandle> filters) {
    MARK_EVENT;

    using Rml::BlendMode;

    // Blit source layer to postprocessing buffer. Do this regardless of whether we actually have any filters to be
    // applied, because we need to resolve the multi-sampled framebuffer in any case.
    // @performance If we have BlendMode::Replace and no filters or mask then we can just blit directly to the destination.
    BlitLayerToPostprocessPrimary(source_handle);

    // Render the filters, the PostprocessPrimary framebuffer is used for both input and output.
    RenderFilters(filters);

    // Render to the destination layer.
    device->SetRenderTarget(0, render_layers.GetLayer(destination_handle).surface.Get());
    device->SetDepthStencilSurface(render_layers.GetLayer(destination_handle).depth_stencil.Get());
    UseProgram_Passthrough(render_layers.GetPostprocessPrimary().texture.Get());

    if (blend_mode == BlendMode::Replace)
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, false);

    DrawFullscreenQuad();

    if (blend_mode == BlendMode::Replace)
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, true);

    if (destination_handle != render_layers.GetTopLayerHandle()) {
        device->SetRenderTarget(0, render_layers.GetTopLayer().surface.Get());
        device->SetDepthStencilSurface(render_layers.GetTopLayer().depth_stencil.Get());
    }
}
#pragma endregion

#pragma region Filters
Rml::CompiledFilterHandle RenderInterface_DX9::CompileFilter(const Rml::String& name,
                                                             const Rml::Dictionary& parameters) {
    if (name == "opacity") {
        auto filter = new CompiledFilter_Passthrough();
        filter->blend_factor = Rml::Get(parameters, "value", 1.0f);

        return reinterpret_cast<Rml::CompiledFilterHandle>(filter);
    } else if (name == "blur") {
        auto filter = new CompiledFilter_Blur();
        filter->sigma = Rml::Get(parameters, "sigma", 1.0f);

        return reinterpret_cast<Rml::CompiledFilterHandle>(filter);
    } else if (name == "drop-shadow") {
        auto filter = new CompiledFilter_DropShadow();
        filter->sigma = Rml::Get(parameters, "sigma", 0.f);
        filter->color = Rml::Get(parameters, "color", Rml::Colourb()).ToPremultiplied();
        filter->offset = Rml::Get(parameters, "offset", Rml::Vector2f(0.f));

        return reinterpret_cast<Rml::CompiledFilterHandle>(filter);
    } else if (name == "brightness") {
        auto filter = new CompiledFilter_ColorMatrix();
        const float value = Rml::Get(parameters, "value", 1.0f);
        filter->color_matrix = Rml::Matrix4f::Diag(value, value, value, 1.f);

        return reinterpret_cast<Rml::CompiledFilterHandle>(filter);
    } else if (name == "contrast") {
        auto filter = new CompiledFilter_ColorMatrix();
        const float value = Rml::Get(parameters, "value", 1.0f);
        const float grayness = 0.5f - 0.5f * value;
        filter->color_matrix = Rml::Matrix4f::Diag(value, value, value, 1.f);
        filter->color_matrix.SetColumn(3, Rml::Vector4f(grayness, grayness, grayness, 1.f));

        return reinterpret_cast<Rml::CompiledFilterHandle>(filter);
    } else if (name == "invert") {
        auto filter = new CompiledFilter_ColorMatrix();
        const float value = Rml::Math::Clamp(Rml::Get(parameters, "value", 1.0f), 0.f, 1.f);
        const float inverted = 1.f - 2.f * value;
        filter->color_matrix = Rml::Matrix4f::Diag(inverted, inverted, inverted, 1.f);
        filter->color_matrix.SetColumn(3, Rml::Vector4f(value, value, value, 1.f));

        return reinterpret_cast<Rml::CompiledFilterHandle>(filter);
    } else if (name == "grayscale") {
        auto filter = new CompiledFilter_ColorMatrix();
        const float value = Rml::Get(parameters, "value", 1.0f);
        const float rev_value = 1.f - value;
        const Rml::Vector3f gray = value * Rml::Vector3f(0.2126f, 0.7152f, 0.0722f);
        // clang-format off
		filter->color_matrix = Rml::Matrix4f::FromRows(
			{gray.x + rev_value, gray.y,             gray.z,             0.f},
			{gray.x,             gray.y + rev_value, gray.z,             0.f},
			{gray.x,             gray.y,             gray.z + rev_value, 0.f},
			{0.f,                0.f,                0.f,                1.f}
		);
        // clang-format on

        return reinterpret_cast<Rml::CompiledFilterHandle>(filter);
    } else if (name == "sepia") {
        auto filter = new CompiledFilter_ColorMatrix();
        const float value = Rml::Get(parameters, "value", 1.0f);
        const float rev_value = 1.f - value;
        const Rml::Vector3f r_mix = value * Rml::Vector3f(0.393f, 0.769f, 0.189f);
        const Rml::Vector3f g_mix = value * Rml::Vector3f(0.349f, 0.686f, 0.168f);
        const Rml::Vector3f b_mix = value * Rml::Vector3f(0.272f, 0.534f, 0.131f);
        // clang-format off
		filter->color_matrix = Rml::Matrix4f::FromRows(
			{r_mix.x + rev_value, r_mix.y,             r_mix.z,             0.f},
			{g_mix.x,             g_mix.y + rev_value, g_mix.z,             0.f},
			{b_mix.x,             b_mix.y,             b_mix.z + rev_value, 0.f},
			{0.f,                 0.f,                 0.f,                 1.f}
		);
        // clang-format on

        return reinterpret_cast<Rml::CompiledFilterHandle>(filter);
    } else if (name == "hue-rotate") {
        // Hue-rotation and saturation values based on: https://www.w3.org/TR/filter-effects-1/#attr-valuedef-type-huerotate
        auto filter = new CompiledFilter_ColorMatrix();
        const float value = Rml::Get(parameters, "value", 1.0f);
        const float s = Rml::Math::Sin(value);
        const float c = Rml::Math::Cos(value);
        // clang-format off
		filter->color_matrix = Rml::Matrix4f::FromRows(
			{0.213f + 0.787f * c - 0.213f * s,  0.715f - 0.715f * c - 0.715f * s,  0.072f - 0.072f * c + 0.928f * s,  0.f},
			{0.213f - 0.213f * c + 0.143f * s,  0.715f + 0.285f * c + 0.140f * s,  0.072f - 0.072f * c - 0.283f * s,  0.f},
			{0.213f - 0.213f * c - 0.787f * s,  0.715f - 0.715f * c + 0.715f * s,  0.072f + 0.928f * c + 0.072f * s,  0.f},
			{0.f,                               0.f,                               0.f,                               1.f}
		);
        // clang-format on

        return reinterpret_cast<Rml::CompiledFilterHandle>(filter);
    } else if (name == "saturate") {
        auto filter = new CompiledFilter_ColorMatrix();
        const float value = Rml::Get(parameters, "value", 1.0f);
        // clang-format off
		filter->color_matrix = Rml::Matrix4f::FromRows(
			{0.213f + 0.787f * value,  0.715f - 0.715f * value,  0.072f - 0.072f * value,  0.f},
			{0.213f - 0.213f * value,  0.715f + 0.285f * value,  0.072f - 0.072f * value,  0.f},
			{0.213f - 0.213f * value,  0.715f - 0.715f * value,  0.072f + 0.928f * value,  0.f},
			{0.f,                      0.f,                      0.f,                      1.f}
		);
        // clang-format on

        return reinterpret_cast<Rml::CompiledFilterHandle>(filter);
    }

    Rml::Log::Message(Rml::Log::LT_WARNING, "Unsupported filter type '%s'.", name.c_str());
    return {};
}

void RenderInterface_DX9::ReleaseFilter(Rml::CompiledFilterHandle filter) {
    delete reinterpret_cast<CompiledFilter*>(filter);
}

void RenderInterface_DX9::RenderFilters(Rml::Span<const Rml::CompiledFilterHandle> filter_handles) {
    MARK_EVENT;

    for (const Rml::CompiledFilterHandle filter_handle : filter_handles) {
        CompiledFilter* p_filter = reinterpret_cast<CompiledFilter*>(filter_handle);

        if (auto filter = rmlui_dynamic_cast<CompiledFilter_MaskImage*>(p_filter); filter) {
            device->SetRenderState(D3DRS_ALPHABLENDENABLE, false);

            auto& source = render_layers.GetPostprocessPrimary();
            auto& blend_mask = render_layers.GetBlendMask();
            auto& destination = render_layers.GetPostprocessSecondary();

            UseProgram_BlendMask(source.texture.Get(), blend_mask.texture.Get());
            device->SetRenderTarget(0, destination.surface.Get());
            device->SetDepthStencilSurface(destination.depth_stencil.Get());

            DrawFullscreenQuad();

            device->SetTexture(1, nullptr);

            render_layers.SwapPostprocessPrimarySecondary();
            device->SetRenderState(D3DRS_ALPHABLENDENABLE, true);
        } else if (auto filter = rmlui_dynamic_cast<CompiledFilter_Passthrough*>(p_filter);
                   filter) {
            device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_BLENDFACTOR);
            device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
            device->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_BLENDFACTOR);
            device->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ZERO);

            device->SetRenderState(D3DRS_BLENDFACTOR,
                                   D3DCOLOR_COLORVALUE(filter->blend_factor,
                                                       filter->blend_factor,
                                                       filter->blend_factor,
                                                       filter->blend_factor));

            auto& source = render_layers.GetPostprocessPrimary();
            auto& destination = render_layers.GetPostprocessSecondary();
            UseProgram_Passthrough(source.texture.Get());
            device->SetRenderTarget(0, destination.surface.Get());
            device->SetDepthStencilSurface(destination.depth_stencil.Get());

            DrawFullscreenQuad();

            render_layers.SwapPostprocessPrimarySecondary();

            // restore
            device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
            device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            device->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_ONE);
            device->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_INVSRCALPHA);
        }
        // must go above Blur becuase of inheritance
        else if (auto filter = rmlui_dynamic_cast<CompiledFilter_DropShadow*>(p_filter); filter) {
            device->SetRenderState(D3DRS_ALPHABLENDENABLE, false);

            Rml::Colourf color = ConvertToColorf(filter->color);

            auto& primary = render_layers.GetPostprocessPrimary();
            auto& secondary = render_layers.GetPostprocessSecondary();
            device->SetRenderTarget(0, secondary.surface.Get());
            device->SetDepthStencilSurface(secondary.depth_stencil.Get());

            const auto tex_coord_limits = CalcTexCoordLimits(scissor_region, viewport);
            const Rml::Vector2f uv_offset = filter->offset / -Rml::Vector2f(viewport);

            UseProgram_DropShadow(primary.texture.Get(), tex_coord_limits, color);
            DrawFullscreenQuad(uv_offset);

            if (filter->sigma >= 0.5f) {
                auto& tertiary = render_layers.GetPostprocessTertiary();
                RenderBlur(filter->sigma, secondary, tertiary, scissor_region);
            }

            UseProgram_Passthrough(primary.texture.Get());
            device->SetRenderState(D3DRS_ALPHABLENDENABLE, true);
            DrawFullscreenQuad();

            render_layers.SwapPostprocessPrimarySecondary();
        }
        // must go below DropShadow becuase of inheritance
        else if (auto filter = rmlui_dynamic_cast<CompiledFilter_Blur*>(p_filter); filter) {
            device->SetRenderState(D3DRS_ALPHABLENDENABLE, false);

            auto& source_destination = render_layers.GetPostprocessPrimary();
            auto& temp = render_layers.GetPostprocessSecondary();

            RenderBlur(filter->sigma, source_destination, temp, scissor_region);

            device->SetRenderState(D3DRS_ALPHABLENDENABLE, true);
        } else if (auto filter = rmlui_dynamic_cast<CompiledFilter_ColorMatrix*>(p_filter);
                   filter) {
            device->SetRenderState(D3DRS_ALPHABLENDENABLE, false);

            auto& source = render_layers.GetPostprocessPrimary();
            auto& destination = render_layers.GetPostprocessSecondary();
            UseProgram_ColorMatrix(source.texture.Get(), filter->color_matrix);
            device->SetRenderTarget(0, destination.surface.Get());
            device->SetDepthStencilSurface(destination.depth_stencil.Get());

            DrawFullscreenQuad();

            render_layers.SwapPostprocessPrimarySecondary();
            device->SetRenderState(D3DRS_ALPHABLENDENABLE, true);
        } else {
            Rml::Log::Message(Rml::Log::LT_WARNING, "Unhandled render filter.");
        }
    }
}
#pragma endregion

#pragma region Shaders
Rml::CompiledShaderHandle RenderInterface_DX9::CompileShader(const Rml::String& name,
                                                             const Rml::Dictionary& parameters) {
    bool is_linear_gradient = name == "linear-gradient";
    bool is_radial_gradient = name == "radial-gradient";
    bool is_conic_gradient = name == "conic-gradient";

    if (is_linear_gradient || is_radial_gradient || is_conic_gradient) {
        auto shader = new CompiledShader_Gradient();

        const bool repeating = Rml::Get(parameters, "repeating", false);
        if (is_linear_gradient) {
            shader->gradient_function = (repeating ? GRADIENT_REPEATING_LINEAR : GRADIENT_LINEAR);
            shader->p = Rml::Get(parameters, "p0", Rml::Vector2f(0.f));
            shader->v = Rml::Get(parameters, "p1", Rml::Vector2f(0.f)) - shader->p;
        } else if (is_radial_gradient) {
            shader->gradient_function = (repeating ? GRADIENT_REPEATING_RADIAL : GRADIENT_RADIAL);
            shader->p = Rml::Get(parameters, "center", Rml::Vector2f(0.f));
            shader->v = Rml::Vector2f(1.f) / Rml::Get(parameters, "radius", Rml::Vector2f(1.f));
        } else if (is_conic_gradient) {
            shader->gradient_function = (repeating ? GRADIENT_REPEATING_CONIC : GRADIENT_CONIC);
            shader->p = Rml::Get(parameters, "center", Rml::Vector2f(0.f));
            const float angle = Rml::Get(parameters, "angle", 0.f);
            shader->v = {Rml::Math::Cos(angle), Rml::Math::Sin(angle)};
        }

        auto it = parameters.find("color_stop_list");
        RMLUI_ASSERT(it != parameters.end() && it->second.GetType() == Rml::Variant::COLORSTOPLIST);
        const Rml::ColorStopList& color_stop_list = it->second.GetReference<Rml::ColorStopList>();
        const int num_stops = Rml::Math::Min((int)color_stop_list.size(), MAX_NUM_STOPS);

        shader->stop_positions.resize(num_stops);
        shader->stop_colors.resize(num_stops);
        for (int i = 0; i < num_stops; i++) {
            const Rml::ColorStop& stop = color_stop_list[i];
            RMLUI_ASSERT(stop.position.unit == Rml::Unit::NUMBER);
            shader->stop_positions[i] = stop.position.number;
            shader->stop_colors[i] = ConvertToColorf(stop.color);
        }

        return reinterpret_cast<Rml::CompiledShaderHandle>(shader);
    } else if (name == "shader") {
        auto shader = new CompiledShader_Shader();

        const Rml::String value = Rml::Get(parameters, "value", Rml::String());
        shader->dimensions = Rml::Get(parameters, "dimensions", Rml::Vector2f(0.f));

        if (value == "creation")
            shader->shader_id = PixelShaderId::Creation;

        return reinterpret_cast<Rml::CompiledShaderHandle>(shader);
    }

    Rml::Log::Message(Rml::Log::LT_WARNING, "Unsupported shader type '%s'.", name.c_str());
    return {};
}

void RenderInterface_DX9::ReleaseShader(Rml::CompiledShaderHandle shader) {
    delete reinterpret_cast<CompiledShader*>(shader);
}

void RenderInterface_DX9::RenderShader(Rml::CompiledShaderHandle shader_handle,
                                       Rml::CompiledGeometryHandle geometry_handle,
                                       Rml::Vector2f translation,
                                       Rml::TextureHandle /* texture */) {
    MARK_EVENT;

    CompiledShader* p_shader = reinterpret_cast<CompiledShader*>(shader_handle);
    CompiledGeometry* geometry = reinterpret_cast<CompiledGeometry*>(geometry_handle);

    if (auto shader = rmlui_dynamic_cast<CompiledShader_Gradient*>(p_shader); shader) {
        RMLUI_ASSERT(shader->stop_positions.size() == shader->stop_colors.size());
        UseProgram_Gradient(translation, *shader);
        RenderGeometry(geometry_handle, translation, TexturePostprocess);
    } else if (auto shader = rmlui_dynamic_cast<CompiledShader_Shader*>(p_shader); shader) {
        UseProgram_Shader(translation, shader->shader_id, shader->dimensions);
        RenderGeometry(geometry_handle, translation, TexturePostprocess);
    } else {
        Rml::Log::Message(Rml::Log::LT_WARNING, "Unhandled render shader.");
    }
}

void RenderInterface_DX9::BlitLayerToPostprocessPrimary(Rml::LayerHandle layer_handle) {
    MARK_EVENT;

    auto& source = render_layers.GetLayer(layer_handle);
    auto& destination = render_layers.GetPostprocessPrimary();

    device->StretchRect(source.surface.Get(),
                        nullptr,
                        destination.surface.Get(),
                        nullptr,
                        D3DTEXF_POINT);
}

void RenderInterface_DX9::RenderBlur(float sigma,
                                     const RenderTarget& source_destination,
                                     const RenderTarget& temp,
                                     const Rml::Rectanglei window) {
    MARK_EVENT;

    RMLUI_ASSERT(&source_destination != &temp);
    RMLUI_ASSERT(window.Valid());

    D3DVIEWPORT9 d3d_viewport{0, 0, 0, 0, 0.0f, 1.0f};
    const Rml::Rectanglei scissor_region_backup = scissor_region;
    const bool scissor_enabled_backup = scissor_enabled;

    int pass_level = 0;
    SigmaToParameters(sigma, pass_level, sigma);

    // Begin by downscaling so that the blur pass can be done at a reduced resolution for large sigma.
    Rml::Rectanglei scissor = window;

    UseProgram_Passthrough({});
    EnableScissorRegion(true);
    SetScissorRegion(scissor);

    // Downscale by iterative half-scaling with bilinear filtering, to reduce aliasing.
    d3d_viewport.Width = viewport.x / 2;
    d3d_viewport.Height = viewport.y / 2;
    device->SetViewport(&d3d_viewport);

    // Scale UVs if we have even dimensions, such that texture fetches align perfectly between texels, thereby producing a 50% blend of
    // neighboring texels.
    const Rml::Vector2f uv_scaling = {
        (viewport.x % 2 == 1) ? (1.f - 1.f / float(viewport.x)) : 1.f,
        (viewport.y % 2 == 1) ? (1.f - 1.f / float(viewport.y)) : 1.f,
    };

    for (int i = 0; i < pass_level; i++) {
        scissor.p0 = (scissor.p0 + Rml::Vector2i(1)) / 2;
        scissor.p1 = Rml::Math::Max(scissor.p1 / 2, scissor.p0);
        const bool from_source = (i % 2 == 0);
        device->SetTexture(0, (from_source ? source_destination : temp).texture.Get());
        device->SetRenderTarget(0, (from_source ? temp : source_destination).surface.Get());
        device->SetDepthStencilSurface(
            (from_source ? temp : source_destination).depth_stencil.Get());

        // Setting a new render target will cause the viewport to be set to the full size of the new render target
        // (documented only on SetRenderTarget docs page, not a single mention in the article about viewport and clipping. thanks again dxvk)
        device->SetViewport(&d3d_viewport);
        SetScissorRegion(scissor);

        DrawFullscreenQuad({}, uv_scaling);
    }

    d3d_viewport.Width = viewport.x;
    d3d_viewport.Height = viewport.y;
    device->SetViewport(&d3d_viewport);

    // Ensure texture data end up in the temp buffer. Depending on the last downscaling, we might need to move it from the source_destination buffer.
    const bool transfer_to_temp_buffer = (pass_level % 2 == 0);
    if (transfer_to_temp_buffer) {
        device->SetTexture(0, source_destination.texture.Get());
        device->SetRenderTarget(0, temp.surface.Get());
        device->SetDepthStencilSurface(temp.depth_stencil.Get());
        DrawFullscreenQuad();
    }

    // Set up uniforms.
    const auto blur_weights = CalcBlurWeights(sigma);
    const auto tex_coord_limits = CalcTexCoordLimits(scissor, viewport);
    UseProgram_Blur(tex_coord_limits, blur_weights);

    auto SetTexelOffset = [this](Rml::Vector2f blur_direction, int texture_dimension) {
        const Rml::Vector2f texel_offset = blur_direction * (1.0f / float(texture_dimension));
        device->SetVertexShaderConstantF(0, texel_offset, 1);
    };

    // Blur render pass - vertical.
    device->SetTexture(0, temp.texture.Get());
    device->SetRenderTarget(0, source_destination.surface.Get());
    device->SetDepthStencilSurface(source_destination.depth_stencil.Get());

    SetTexelOffset({0.f, 1.f}, viewport.y);
    DrawFullscreenQuad();

    // Blur render pass - horizontal.
    device->SetTexture(0, source_destination.texture.Get());
    device->SetRenderTarget(0, temp.surface.Get());
    device->SetDepthStencilSurface(temp.depth_stencil.Get());

    // Add a 1px transparent border around the blur region by first clearing with a padded scissor. This helps prevent
    // artifacts when upscaling the blur result in the later step. On Intel and AMD, we have observed that during
    // blitting with linear filtering, pixels outside the 'src' region can be blended into the output. On the other
    // hand, it looks like Nvidia clamps the pixels to the source edge, which is what we really want. Regardless, we
    // work around the issue with this extra step.
    const auto clear_scissor = scissor.Extend(1);
    const D3DRECT clear_rect{clear_scissor.Left(),
                             clear_scissor.Top(),
                             clear_scissor.Right(),
                             clear_scissor.Bottom()};
    device->Clear(1, &clear_rect, D3DCLEAR_TARGET, D3DCOLOR_BLACK, 0, 0);

    SetTexelOffset({1.f, 0.f}, viewport.x);
    DrawFullscreenQuad();

    // Blit the blurred image to the scissor region with upscaling.
    const RECT src_rect{scissor.Left(), scissor.Top(), scissor.Right(), scissor.Bottom()};
    const RECT dst_rect{window.Left(), window.Top(), window.Right(), window.Bottom()};

    device->StretchRect(temp.surface.Get(),
                        &src_rect,
                        source_destination.surface.Get(),
                        &dst_rect,
                        D3DTEXF_LINEAR);

    // The above upscale blit might be jittery at low resolutions (large pass levels). This is especially noticeable when moving an element with
    // backdrop blur around or when trying to click/hover an element within a blurred region since it may be rendered at an offset. For more stable
    // and accurate rendering we next upscale the blur image by an exact power-of-two. However, this may not fill the edges completely so we need to
    // do the above first. Note that this strategy may sometimes result in visible seams. Alternatively, we could try to enlarge the window to the
    // next power-of-two size and then downsample and blur that.
    scissor.p0 *= (1 << pass_level);
    scissor.p1 *= (1 << pass_level);
    const RECT target_rect{scissor.Left(), scissor.Top(), scissor.Right(), scissor.Bottom()};
    if (scissor != scissor_region_backup) {
        device->StretchRect(temp.surface.Get(),
                            &src_rect,
                            source_destination.surface.Get(),
                            &target_rect,
                            D3DTEXF_LINEAR);
    }

    // Restore render state.
    EnableScissorRegion(scissor_enabled_backup);
    SetScissorRegion(scissor_region_backup);
    device->SetRenderTarget(0, source_destination.surface.Get());
    device->SetDepthStencilSurface(source_destination.depth_stencil.Get());
}
#pragma endregion