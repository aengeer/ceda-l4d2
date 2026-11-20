#include "shared.hlsl"

float2 g_texel_offset : register(c16);

// https://aras-p.info/blog/2016/04/08/solving-dx9-half-pixel-offset/
// https://web.archive.org/web/20090812055103/http://www.sjbrown.co.uk/2003/05/01/fix-directx-rasterisation
float4 final_position(float4 screen_position) {
  float4 result = screen_position;
  result.xy += g_texel_offset * result.ww;
  result.z = 0; // (afaik) DirectX 9 always performs z-clipping
  return result;
}