#include "shared.hlsl"

sampler2D g_texture : register(s0);

float4 main(PixelInput_Main input) : SV_TARGET {
  return input.color * tex2D(g_texture, input.tex_coord);
}