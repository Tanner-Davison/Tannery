#version 450

layout(set = 0, binding = 0) uniform CameraUBO {
  mat4 view;
  mat4 proj;
  vec4 lightDirection;
} ubo;

// the sun's view: the closest distance it saw at each pixel
layout(set = 0, binding = 1) uniform sampler2D shadowMap;

// set 1     = per-material (MaterialDescriptors)
// binding 0 = the texture + its sampler
layout(set = 1, binding = 0) uniform sampler2D texSampler;

layout(location = 0) in vec3 fragColor; // still passed through; unused now that we sample
layout(location = 1) in vec2 fragUV;
layout(location = 2) in vec3 fragNormal;
layout(location = 3) in vec4 fragSunPos;
layout(location = 0) out vec4 outColor;

// How much of the sun reaches this point: 1.0 = all of it, 0.0 = blocked, between = a soft edge
// facing: 1.0 = the surface points straight at the sun, 0.0 = the light only skims it
float sunVisibility(float facing) {
  vec3 spot = fragSunPos.xyz / fragSunPos.w;
  vec2 mapUV = spot.xy * 0.5 + 0.5; // clip space is -1..1, the map is 0..1

  // The bias stops a surface shadowing itself (acne). The more the light skims, the more the
  // distance changes across one map pixel, so the bias grows with that slope.
  // 0.0011 suits a 2048 map covering 16 units; retune it if either changes.
  float c = max(facing, 0.05);
  float slope = sqrt(1.0 - c * c) / c; // tan(angle): 0 head-on, large when skimming
  float bias = clamp(0.0011 * slope, 0.0005, 0.006);

  // PCF: check nearby map pixels, then average the answers (never the distances).
  // The outer pixels count by how much of them the 3x3 block covers, so the edge fades smoothly.
  vec2 mapSize = vec2(textureSize(shadowMap, 0));
  vec2 position = mapUV * mapSize - 0.5; // measured in map pixels, from pixel centers
  vec2 corner = floor(position);
  vec2 f = position - corner; // how far we are between two pixels, 0..1

  float lit = 0.0;
  for (int x = -1; x <= 2; ++x) {
    float weightX = x == -1 ? 1.0 - f.x : (x == 2 ? f.x : 1.0);
    for (int y = -1; y <= 2; ++y) {
      float weightY = y == -1 ? 1.0 - f.y : (y == 2 ? f.y : 1.0);
      float closest = texture(shadowMap, (corner + vec2(x, y) + 0.5) / mapSize).r;
      lit += weightX * weightY * (spot.z - bias > closest ? 0.0 : 1.0);
    }
  }
  return lit / 9.0; // the weights always add up to 3 x 3
}

void main() {
  vec3 normal = normalize(fragNormal);
  vec3 toLight = ubo.lightDirection.xyz;

  float facing = clamp(dot(normal, toLight), 0.0, 1.0);
  float brightness = facing * ubo.lightDirection.w;
  brightness *= sunVisibility(facing); // ambient stays, so shadows are dark but not black
  float ambient = 0.08f;
  vec3 color = texture(texSampler, fragUV).rgb;

  outColor = vec4((color * (brightness + ambient)), 1.0);
}
