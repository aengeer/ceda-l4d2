#include "shared.hlsl"

sampler2D g_texture : register(s0);

float2 tex_coord_min : register(c0);
float2 tex_coord_max : register(c1);
float weights[BLUR_NUM_WEIGHTS] : register(c2);

float4 main(PixelInput_Blur input) : SV_TARGET {
  float4 color = float4(0.0, 0.0, 0.0, 0.0);

  for (int i = 0; i < BLUR_SIZE; i++) {
    float2 in_region = step(tex_coord_min, input.tex_coord[i]) *
                       step(input.tex_coord[i], tex_coord_max);
    color += tex2D(g_texture, input.tex_coord[i]) * in_region.x * in_region.y *
             weights[abs(i - BLUR_NUM_WEIGHTS + 1)];
  }

  return color;
}