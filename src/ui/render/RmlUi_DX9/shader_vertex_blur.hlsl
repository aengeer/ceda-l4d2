#include "shared_vertex.hlsl"

float2 offset : register(c0);

PixelInput_Blur main(VertexInput_Blur input) {
  PixelInput_Blur output;

  for (int i = 0; i < BLUR_SIZE; i++)
    output.tex_coord[i] =
        input.tex_coord - float(i - BLUR_NUM_WEIGHTS + 1) * offset;

  output.position = final_position(float4(input.position.xy, 1.0, 1.0));

  return output;
}