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

// 1.0 = the sun reaches this point, 0.0 = something closer to the sun blocks it
float sunVisibility() {
  vec3 spot = fragSunPos.xyz / fragSunPos.w;
  vec2 mapUV = spot.xy * 0.5 + 0.5; // clip space is -1..1, the map is 0..1
  float closest = texture(shadowMap, mapUV).r;
  float bias = 0.001; // about 0.02 world units: stops a surface shadowing itself (acne)
  return spot.z - bias > closest ? 0.0 : 1.0;
}

void main() {
  vec3 normal = normalize(fragNormal);
  vec3 toLight = ubo.lightDirection.xyz;

  float brightness = max(dot(normal, toLight), 0.0) * ubo.lightDirection.w;
  brightness *= sunVisibility(); // ambient stays, so shadows are dark but not black
  float ambient = 0.08f;
  vec3 color = texture(texSampler, fragUV).rgb;

  outColor = vec4((color * (brightness + ambient)), 1.0);
}
