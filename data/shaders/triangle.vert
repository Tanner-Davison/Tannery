#version 450

layout(binding = 0) uniform CameraUBO {
  mat4 view;
  mat4 proj;
  vec4 lightDirection;
  mat4 lightViewProj;
} ubo;
layout(push_constant) uniform ObjectPushConstants {
  mat4 model;
} obj;
// IN
// location = "there [i] position in the list from Vertex.hpp"
layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;
layout(location = 2) in vec2 inUV; // arrives from vertex struct
layout(location = 3) in vec3 inNormal;

// OUT
// these locations = dont reuse the numbers just start from 0 and match them in the triangle.frag
layout(location = 0) out vec3 fragColor;
layout(location = 1) out vec2 fragUV;
layout(location = 2) out vec3 fragNormal;
layout(location = 3) out vec4 fragSunPos; // where the sun sees this point

void main() {
  // right to left model= local to world, view= world to camera, proj= camera to clip
  gl_Position = ubo.proj * ubo.view * obj.model * vec4(inPosition, 1.0);
  fragColor = inColor;
  fragUV = inUV;
  fragNormal = mat3(obj.model) * inNormal;
  // the same math as shadow.vert, so both passes agree on every distance
  fragSunPos = ubo.lightViewProj * obj.model * vec4(inPosition, 1.0);
}
