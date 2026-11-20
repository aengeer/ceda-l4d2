#include "shared.hlsl"

sampler2D g_texture : register(s0);
sampler2D g_texture_mask : register(s1);

float4 main(PixelInput_Passthrough input) : SV_TARGET {
  float4 tex_color = tex2D(g_texture, input.tex_coord);
  float mask_alpha = tex2D(g_texture_mask, input.tex_coord).a;

  return tex_color * mask_alpha;
}