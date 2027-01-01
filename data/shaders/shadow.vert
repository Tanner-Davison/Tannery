#version 450

layout(set = 0, binding = 0) uniform CameraUBO {
  mat4 view;
  mat4 proj;
  vec4 lightDirection;
  mat4 lightViewProj;
} ubo;

layout(push_constant) uniform ObjectPushConstants {
  mat4 model;
} obj;

layout(location = 0) in vec3 inPosition;

void main() {
  gl_Position = ubo.lightViewProj * obj.model * vec4(inPosition, 1.0);
}
