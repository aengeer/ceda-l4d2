#include "shared.hlsl"

// linear: starting point
// radial: center
// conic: center
float2 p;

// linear: vector to ending point
// radial: 2d curvature (inverse radius)
// conic: angled unit vector
float2 v;

int func;
int num_stops;

float4 stop_colors[MAX_NUM_STOPS];

// normalized, 0 -> starting point, 1 -> ending point
float stop_positions[MAX_NUM_STOPS];

float4 mix_stop_colors(float t) {
  float4 color = stop_colors[0];

  for (int i = 1; i < num_stops; i++)
    color = lerp(color, stop_colors[i],
                 smoothstep(stop_positions[i - 1], stop_positions[i], t));

  return color;
}

float4 main(PixelInput_Main input) : SV_TARGET {
  float t = 0.0;

  if (func == GRADIENT_LINEAR || func == GRADIENT_REPEATING_LINEAR) {
    float dist_square = dot(v, v);
    float2 V = input.tex_coord - p;
    t = dot(v, V) / dist_square;
  } else if (func == GRADIENT_RADIAL || func == GRADIENT_REPEATING_RADIAL) {
    float2 V = input.tex_coord - p;
    t = length(v * V);
  } else if (func == GRADIENT_CONIC || func == GRADIENT_REPEATING_CONIC) {
    float2x2 R = float2x2(v.x, v.y, -v.y, v.x);
    float2 V = mul(R, input.tex_coord - p);
    t = 0.5 + atan2(-V.x, V.y) / (2.0 * PI);
  }

  if (func == GRADIENT_REPEATING_LINEAR || func == GRADIENT_REPEATING_RADIAL ||
      func == GRADIENT_REPEATING_CONIC) {
    float t0 = stop_positions[0];
    float t1 = stop_positions[num_stops - 1];
    t = t0 + fmod(t - t0, t1 - t0);
  }

  return input.color * mix_stop_colors(t);
}
