#version 450

layout(set = 0, binding = 0) uniform CameraUBO {
  mat4 view;
  mat4 proj;
  vec4 lightDirection;
} ubo;

// set 1     = per-material (MaterialDescriptors)
// binding 0 = the texture + its sampler
layout(set = 1, binding = 0) uniform sampler2D texSampler;

layout(location = 0) in vec3 fragColor; // still passed through; unused now that we sample
layout(location = 1) in vec2 fragUV;
layout(location = 2) in vec3 fragNormal;
layout(location = 0) out vec4 outColor;

void main() {
  vec3 normal = normalize(fragNormal);
  vec3 toLight = ubo.lightDirection.xyz;

  float brightness = max(dot(normal, toLight), 0.0) * ubo.lightDirection.w;
  float ambient = 0.08f;
  vec3 color = texture(texSampler, fragUV).rgb;

  outColor = vec4((color * (brightness + ambient)), 1.0);
}
