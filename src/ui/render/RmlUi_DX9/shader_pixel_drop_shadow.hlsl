#include "shared.hlsl"

sampler2D g_texture : register(s0);

float2 tex_coord_min : register(c0);
float2 tex_coord_max : register(c1);
float4 color : register(c2);

float4 main(PixelInput_Passthrough input) : SV_TARGET {
  // float2 in_region = step(tex_coord_min, input.tex_coord) *
  // step(input.tex_coord, tex_coord_max);
  float2 in_region = float2(1.0, 1.0);
  return tex2D(g_texture, input.tex_coord).a * in_region.x * in_region.y *
         color;
}