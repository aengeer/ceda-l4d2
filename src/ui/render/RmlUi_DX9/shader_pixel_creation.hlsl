// "Creation" by Danilo Guanabara
// Based on https://www.shadertoy.com/view/XsXXDn

#include "shared.hlsl"

float2 dimensions : register(c0);
float time : register(c1);

float4 main(PixelInput_Main input) : SV_TARGET {
  float3 c = float3(0.0, 0.0, 0.0);
  float l = 0.0;

  for (int i = 0; i < 3; i++) {
    float2 p = input.tex_coord;
    float2 uv = p;
    p -= 0.5;
    p.x *= dimensions.x / dimensions.y;
    float z = time + float(i) * 0.07;
    l = length(p);
    uv += p / l * (sin(z) + 1.0) * abs(sin(l * 9.0 - z - z));

    float2 wrappedUV = uv - 1.0 * floor(uv / 1.0);
    c[i] = 0.01 / length(wrappedUV - 0.5);
  }

  return float4(c / l, input.color.a);
}
