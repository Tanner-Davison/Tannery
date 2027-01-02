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

  vec2 mapSize = vec2(textureSize(shadowMap, 0));

  // The bias stops a surface shadowing itself (acne). The more the light skims, the more the
  // distance changes across one map pixel, so the bias grows with that slope. A bigger map has
  // smaller pixels, so it needs less. 3.0 suits a sun box 16 units wide and 20 deep.
  float c = max(facing, 0.05);
  float slope = sqrt(1.0 - c * c) / c; // tan(angle): 0 head-on, large when skimming
  float bias = clamp(3.0 * slope / mapSize.x, 1.0 / mapSize.x, 0.006);

  // PCF: check the map pixels around this spot, then average the answers (never the distances).
  // Closer pixels count more, fading to nothing 3 pixels away, so the edge has no visible steps.
  vec2 position = mapUV * mapSize; // measured in map pixels
  vec2 corner = floor(position - 0.5);

  float lit = 0.0;
  float total = 0.0;
  for (int x = -2; x <= 3; ++x) {
    for (int y = -2; y <= 3; ++y) {
      vec2 center = corner + vec2(x, y) + 0.5; // the middle of this map pixel
      vec2 closeness = max(3.0 - abs(center - position), 0.0);
      float weight = closeness.x * closeness.y;

      float closest = texture(shadowMap, center / mapSize).r;
      lit += weight * (spot.z - bias > closest ? 0.0 : 1.0);
      total += weight;
    }
  }
  return lit / total;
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
