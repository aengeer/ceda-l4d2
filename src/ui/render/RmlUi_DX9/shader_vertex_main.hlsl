#include "shared_vertex.hlsl"

float4x4 transform : register(c0);
float2 translate : register(c4);

PixelInput_Main main(VertexInput_Main input) {
  PixelInput_Main output;

  float2 translated = input.position + translate;
  float4 transformed = mul(transform, float4(translated, 0.0f, 1.0f));
  output.position = final_position(transformed);

  output.color = input.color;
  output.tex_coord = input.tex_coord;

  return output;
}