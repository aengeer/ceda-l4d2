#ifndef RMLUI_BACKENDS_RENDERER_D3D9_H
#define RMLUI_BACKENDS_RENDERER_D3D9_H

#include "RmlUi_DX9/shared.h"
#include <RmlUi/Core/RenderInterface.h>
#include <d3d9.h>
#include <optional>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

class DX9Mark {
public:
    static void Begin(const char* str) {
        size_t len = mbstowcs(nullptr, &str[0], 0);
        std::wstring wstr(len, 0);
        mbstowcs(&wstr[0], &str[0], wstr.size());

        D3DPERF_BeginEvent(D3DCOLOR_XRGB(127, 0, 255), wstr.c_str());
    }

    static void End() {
        D3DPERF_EndEvent();
    }

    DX9Mark(const char* str) {
        Begin(str);
    }
    ~DX9Mark() {
        End();
    }
};

#define MARK_EVENT_NAME(x) DX9Mark mark(x);

#define MARK_EVENT MARK_EVENT_NAME(__FUNCTION__)

#define BEGIN_EVENT(fmt, ...)                        \
    {                                                \
        char buffer[1024] = {0};                     \
        snprintf(buffer, 1024, "" fmt, __VA_ARGS__); \
        DX9Mark::Begin(buffer);                      \
    }

#define END_EVENT DX9Mark::End()

enum class PixelShaderId {
    None,
    Color,
    Texture,
    Passthrough,
    Gradient,
    Creation,
    BlendMask,
    ColorMatrix,
    Blur,
    DropShadow,
};

enum class VertexShaderId {
    None,
    Main,
    Passthrough,
    Blur,
};

enum class ProgramId {
    None,
    Color,
    Texture,
    Gradient,
    Creation,
    Passthrough,
    ColorMatrix,
    BlendMask,
    Blur,
    DropShadow,
};

using BlurWeightsArray = Rml::Array<float, BLUR_NUM_WEIGHTS>;

class RenderInterface_DX9 : public Rml::RenderInterface {
public:
    RenderInterface_DX9(IDirect3DDevice9* device);
    virtual ~RenderInterface_DX9();

    void BeginFrame();
    void EndFrame();

    void SetViewport(int width, int height);
    void GetViewport(int& width, int& height);

    bool CaptureScreen(int& out_width,
                       int& out_height,
                       int& out_num_components,
                       Rml::UniquePtr<Rml::byte[]>& out_data);

    // Rml::RenderInterface required functions

    Rml::CompiledGeometryHandle CompileGeometry(Rml::Span<const Rml::Vertex> vertices,
                                                Rml::Span<const int> indices) override;
    void RenderGeometry(Rml::CompiledGeometryHandle geometry,
                        Rml::Vector2f translation,
                        Rml::TextureHandle texture) override;
    void ReleaseGeometry(Rml::CompiledGeometryHandle geometry) override;

    Rml::TextureHandle LoadTexture(Rml::Vector2i& texture_dimensions,
                                   const Rml::String& source) override;
    Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte> source,
                                       Rml::Vector2i source_dimensions) override;
    void ReleaseTexture(Rml::TextureHandle texture) override;

    void EnableScissorRegion(bool enable) override;
    void SetScissorRegion(Rml::Rectanglei region) override;

    // Rml::RenderInterface optional functions

    void EnableClipMask(bool enable) override;
    void RenderToClipMask(Rml::ClipMaskOperation operation,
                          Rml::CompiledGeometryHandle geometry,
                          Rml::Vector2f translation) override;

    void SetTransform(const Rml::Matrix4f* transform) override;

    Rml::LayerHandle PushLayer() override;
    void CompositeLayers(Rml::LayerHandle source,
                         Rml::LayerHandle destination,
                         Rml::BlendMode blend_mode,
                         Rml::Span<const Rml::CompiledFilterHandle> filters) override;
    void PopLayer() override;

    Rml::TextureHandle SaveLayerAsTexture() override;
    Rml::CompiledFilterHandle SaveLayerAsMaskImage() override;

    Rml::CompiledFilterHandle CompileFilter(const Rml::String& name,
                                            const Rml::Dictionary& parameters) override;
    void ReleaseFilter(Rml::CompiledFilterHandle filter) override;

    Rml::CompiledShaderHandle CompileShader(const Rml::String& name,
                                            const Rml::Dictionary& parameters) override;
    void RenderShader(Rml::CompiledShaderHandle shader,
                      Rml::CompiledGeometryHandle geometry,
                      Rml::Vector2f translation,
                      Rml::TextureHandle texture) override;
    void ReleaseShader(Rml::CompiledShaderHandle shader) override;

private:
    struct RenderTarget {
        ComPtr<IDirect3DTexture9> texture;
        ComPtr<IDirect3DSurface9> surface;
        ComPtr<IDirect3DSurface9> depth_stencil = nullptr;

        RenderTarget() = default;
        RenderTarget(IDirect3DDevice9* device, Rml::Vector2i dimensions);
    };

    struct CompiledGeometry {
        ComPtr<IDirect3DVertexBuffer9> vertex_buffer;
        ComPtr<IDirect3DIndexBuffer9> index_buffer;
        UINT vertex_count;
        UINT primitive_count;
    };

    struct CompiledFilter {
        RMLUI_RTTI_Declare(CompiledFilter)

            virtual ~CompiledFilter() {
        }
    };

    struct CompiledFilter_MaskImage : public CompiledFilter {
        RMLUI_RTTI_DeclareWithParent(CompiledFilter_MaskImage, CompiledFilter)

            CompiledFilter_MaskImage() {
        }
    };

    struct CompiledFilter_Passthrough : public CompiledFilter {
        RMLUI_RTTI_DeclareWithParent(CompiledFilter_Passthrough, CompiledFilter)

            float blend_factor = 0.f;

        CompiledFilter_Passthrough() {
        }
    };

    struct CompiledFilter_ColorMatrix : public CompiledFilter {
        RMLUI_RTTI_DeclareWithParent(CompiledFilter_ColorMatrix, CompiledFilter)

            Rml::Matrix4f color_matrix = {};

        CompiledFilter_ColorMatrix() {
        }
    };

    struct CompiledFilter_Blur : public CompiledFilter {
        RMLUI_RTTI_DeclareWithParent(CompiledFilter_Blur, CompiledFilter)

            float sigma = 0.f;

        CompiledFilter_Blur() {
        }
    };

    struct CompiledFilter_DropShadow : public CompiledFilter_Blur {
        RMLUI_RTTI_DeclareWithParent(CompiledFilter_DropShadow, CompiledFilter_Blur)

            Rml::Vector2f offset = {};
        Rml::ColourbPremultiplied color = {};

        CompiledFilter_DropShadow() {
        }
    };

    struct CompiledShader {
        RMLUI_RTTI_Declare(CompiledShader)

            virtual ~CompiledShader() {
        }
    };

    struct CompiledShader_Gradient : public CompiledShader {
        RMLUI_RTTI_DeclareWithParent(CompiledShader_Gradient, CompiledShader)

            int gradient_function = 0;  // GRADIENT_* defines in RmlUi_DX9/shared.h
        Rml::Vector2f p = {};
        Rml::Vector2f v = {};
        Rml::Vector<float> stop_positions = {};
        Rml::Vector<Rml::Colourf> stop_colors = {};

        CompiledShader_Gradient() {
        }
    };

    struct CompiledShader_Shader : public CompiledShader {
        RMLUI_RTTI_DeclareWithParent(CompiledShader_Shader, CompiledShader)

            PixelShaderId shader_id = PixelShaderId::None;
        Rml::Vector2f dimensions = {};

        CompiledShader_Shader() {
        }
    };

    void UseVertexShader_Main(Rml::Vector2f translation);
    void UseVertexShader_Passthrough();
    void UseVertexShader_Blur();

    void UsePixelShader_Color();
    void UsePixelShader_Texture(std::optional<IDirect3DBaseTexture9*> texture);
    void UsePixelShader_Passthrough(std::optional<IDirect3DBaseTexture9*> texture);
    void UsePixelShader_Gradient(CompiledShader_Gradient& data);
    void UsePixelShader_BlendMask(IDirect3DBaseTexture9* texture, IDirect3DBaseTexture9* mask);
    void UsePixelShader_ColorMatrix(IDirect3DBaseTexture9* texture,
                                    const Rml::Matrix4f& color_matrix);
    void UsePixelShader_Blur(Rml::Rectanglef tex_coord, const BlurWeightsArray& weights);
    void UsePixelShader_DropShadow(IDirect3DBaseTexture9* texture,
                                   Rml::Rectanglef tex_coord,
                                   Rml::Colourf colour);

    void UseProgram_Color(Rml::Vector2f translation);
    void UseProgram_Texture(std::optional<IDirect3DBaseTexture9*> texture,
                            Rml::Vector2f translation);
    void UseProgram_Gradient(Rml::Vector2f translation, CompiledShader_Gradient& data);
    void UseProgram_Passthrough(std::optional<IDirect3DBaseTexture9*> texture);
    void UseProgram_ColorMatrix(IDirect3DBaseTexture9* texture, const Rml::Matrix4f& color_matrix);
    void UseProgram_BlendMask(IDirect3DBaseTexture9* texture, IDirect3DBaseTexture9* mask);
    void UseProgram_Blur(Rml::Rectanglef tex_coord, const BlurWeightsArray& weights);
    void UseProgram_DropShadow(IDirect3DBaseTexture9* texture,
                               Rml::Rectanglef tex_coord,
                               Rml::Colourf colour);

    void UseProgram_Shader(Rml::Vector2f translation,
                           PixelShaderId pixel_shader,
                           Rml::Vector2f dimensions);

    void DrawFullscreenQuad();
    void DrawFullscreenQuad(Rml::Vector2f uv_offset, Rml::Vector2f uv_scaling = Rml::Vector2f(1.f));
    void BlitLayerToPostprocessPrimary(Rml::LayerHandle layer_handle);

    void RenderBlur(float sigma,
                    const RenderTarget& source_destination,
                    const RenderTarget& temp,
                    const Rml::Rectanglei window);
    void RenderFilters(Rml::Span<const Rml::CompiledFilterHandle> filter_handles);

private:
    // Can be passed to RenderGeometry() to enable texture rendering without changing the bound
    // texture.
    static constexpr Rml::TextureHandle TextureEnableWithoutBinding = Rml::TextureHandle(-1);
    // Can be passed to RenderGeometry() to leave the bound texture and used program unchanged.
    static constexpr Rml::TextureHandle TexturePostprocess = Rml::TextureHandle(-2);

    friend class RenderLayerStack;

    /*
        Manages render targets, including the layer stack and postprocessing framebuffers.

        Layers can be pushed and popped, creating new framebuffers as needed. Typically, geometry is
       rendered to the top layer. The layer framebuffers may have MSAA enabled.

        Postprocessing framebuffers are separate from the layers, and are commonly used to apply
       texture-wide effects such as filters. They are used both as input and output during
       rendering, and do not use MSAA.
     */
    class RenderLayerStack {
    public:
        RenderLayerStack(RenderInterface_DX9* render_interface);
        ~RenderLayerStack();

        void Initialize();

        void BeginFrame();
        void EndFrame();

        // Push a new layer. All references to previously retrieved layers are invalidated.
        Rml::LayerHandle PushLayer();

        // Pop the top layer. All references to previously retrieved layers are invalidated.
        void PopLayer();

        const RenderTarget& GetLayer(Rml::LayerHandle layer) const;
        const RenderTarget& GetTopLayer() const;
        Rml::LayerHandle GetTopLayerHandle() const;

        const RenderTarget& GetPostprocessPrimary() {
            return fb_postprocess.at(0);
        }
        const RenderTarget& GetPostprocessSecondary() {
            return fb_postprocess.at(1);
        }
        const RenderTarget& GetPostprocessTertiary() {
            return fb_postprocess.at(2);
        }
        const RenderTarget& GetBlendMask() {
            return fb_postprocess.at(3);
        }

        void SwapPostprocessPrimarySecondary();

    private:
        RenderInterface_DX9* render_interface;

        // The number of active layers is manually tracked since we re-use the framebuffers stored
        // in the fb_layers stack.
        int layers_size = 0;

        Rml::Vector<RenderTarget> fb_layers;
        Rml::Array<RenderTarget, 4> fb_postprocess;
    };

    RenderLayerStack render_layers = {this};

private:
    Rml::Vector2i viewport = {};

    Rml::Matrix4f projection = {};
    Rml::Matrix4f transform = {};

    Rml::Rectanglei scissor_region = {};
    bool scissor_enabled = false;

    ComPtr<IDirect3DDevice9> device;
    ComPtr<IDirect3DSurface9> back_buffer;

    Rml::SmallUnorderedMap<PixelShaderId, ComPtr<IDirect3DPixelShader9>> pixel_shaders = {};
    Rml::SmallUnorderedMap<VertexShaderId, ComPtr<IDirect3DVertexShader9>> vertex_shaders = {};
    Rml::SmallUnorderedMap<VertexShaderId, ComPtr<IDirect3DVertexDeclaration9>>
        vertex_declarations = {};

    Rml::CompiledGeometryHandle fullscreen_quad_geometry;
};

#endif