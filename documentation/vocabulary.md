# Vocabulary

Plain-language meanings of the words used in this engine. For Vulkan function calls, see
[vulkan-call-dictionary.md](vulkan_definitions/vulkan-call-dictionary.md).

## Shapes

| Word            | Meaning                                                                                | Looks like                                                               | In this project     |
| --------------- | -------------------------------------------------------------------------------------- | ------------------------------------------------------------------------ | ------------------- |
| **Vertex**      | One point of a shape, with all its facts bundled together                              | `Vertex v{pos, color, uv, normal};`                                      | `Vertex.hpp`        |
| **Position**    | Where a point is                                                                       | `glm::vec3 pos = {-0.5f, -0.5f, 0.0f};`                                  | `pos`               |
| **Normal**      | Which way the surface faces: a needle sticking straight out of it, 1 long              | `glm::vec3 normal = {0.0f, 0.0f, 1.0f};` (faces +Z)                      | `normal`            |
| **UV**          | Which spot on the picture this point uses, from (0, 0) top-left to (1, 1) bottom-right | `glm::vec2 uv = {0.5f, 0.5f};` (middle of the picture)                   | `uv`                |
| **Index**       | The number of a vertex, so triangles can share vertices                                | `uint32_t`, in a list: `{0, 1, 2, 2, 3, 0}` is two triangles             | `MeshData::indices` |
| **Mesh**        | The vertices and indices that make up one shape                                        | avocado: 406 vertices, 2046 indices (682 triangles)                      | `Mesh.hpp`          |
| **Model**       | A mesh plus its texture and material, loaded from a file                               | `Model avocado;` holds a `Mesh`, a `Texture` and a `MaterialDescriptors` | `Model.hpp`         |
| **glTF / .glb** | A standard 3D model file. `.glb` packs everything into one file                        | a file with lists named `POSITION`, `NORMAL`, `TEXCOORD_0`               | `avocado.glb`       |

## Math

| Word                           | Meaning                                                                          | Looks like                                                     | In code                                          |
| ------------------------------ | -------------------------------------------------------------------------------- | -------------------------------------------------------------- | ------------------------------------------------ |
| **Vector**                     | A few numbers together, used for a position, direction or color                  | `vec2 (x, y)`, `vec3 (x, y, z)`, `vec4 (x, y, z, w)`           | `glm::vec3`                                      |
| **Direction**                  | Which way something points. Moving it changes nothing                            | `{0, 1, 0}` is up, `{1, 0, 0}` is +X                           | a normal, `forward()`                            |
| **Normalize**                  | Make a vector exactly 1 long without changing where it points                    | `(3, 0, 4)` is 5 long, so it becomes `(0.6, 0, 0.8)`           | `normalize(v)`                                   |
| **Dot product**                | Compares two directions (each 1 long): 1 = same way, 0 = sideways, -1 = opposite | a `float`: `dot((0, 1, 0), (0, 1, 0)) = 1`                     | `dot(normal, toLight)`                           |
| **Matrix**                     | A grid of numbers that can move, turn and resize points                          | 4 x 4 = 16 floats, 64 bytes. `glm::mat4(1.0f)` changes nothing | `glm::mat4`                                      |
| **Translate / rotate / scale** | Move / turn / resize                                                             | `glm::translate(glm::mat4(1.0f), glm::vec3(1.5f, 0.0f, 0.0f))` | `translate * rotate * scale`, read right to left |

## Spaces

| Word                  | Meaning                                                        | Looks like                                                       |
| --------------------- | -------------------------------------------------------------- | ---------------------------------------------------------------- |
| **Local space**       | The object as it was modeled, before it is placed in the world | a quad corner at `(0.5, 0.5, 0)`                                 |
| **World space**       | Where things are in the scene                                  | the same corner after moving the quad by 3 on x: `(3.5, 0.5, 0)` |
| **Model matrix**      | Takes local to world                                           | `glm::mat4 model`, sent as `obj.model`                           |
| **View matrix**       | Takes world to what the camera sees                            | `glm::mat4 view = camera.viewMatrix();`                          |
| **Projection matrix** | Adds perspective, so far things look smaller                   | `glm::mat4 proj = glm::perspective(...)`                         |

## Textures

| Word           | Meaning                                                             | Looks like                                                          | In this project               |
| -------------- | ------------------------------------------------------------------- | ------------------------------------------------------------------- | ----------------------------- |
| **Texture**    | A picture stored on the GPU                                         | 2048 x 2048 colors (the avocado's)                                  | `Texture.hpp`                 |
| **Texel**      | One dot of a texture (a pixel is one dot of the screen)             | 4 bytes, red green blue alpha: `(255, 0, 0, 255)` is red            |                               |
| **Sample**     | Look up the color at a UV spot, often blending nearby texels        | give it a `vec2`, get a `vec4` color: `(0.4, 0.8, 0.2, 1.0)`        | `texture(texSampler, fragUV)` |
| **Sampler**    | The rules for sampling: blending, mipmaps, and UVs outside 0 to 1   | `VK_FILTER_LINEAR` (blend), `VK_SAMPLER_ADDRESS_MODE_REPEAT` (tile) | the `sampler` in `App`        |
| **Mipmaps**    | Smaller copies of a texture, used when it is far away               | 2048, 1024, 512 ... 4, 2, 1                                         | `Texture.cpp`                 |
| **Unwrapping** | Giving a model UVs, like peeling an orange and laying the skin flat | each vertex gets a `uv`, done in a program like Blender             |                               |

## Lighting

| Word                  | Meaning                                                                            | Looks like                                                     |
| --------------------- | ---------------------------------------------------------------------------------- | -------------------------------------------------------------- |
| **Diffuse light**     | Light that depends on the angle: facing the light is bright, facing away gets none | `float brightness = max(dot(normal, toLight), 0.0);`           |
| **Ambient light**     | A small, equal amount of light everywhere, so dark sides are not pure black        | `float ambient = 0.1;`                                         |
| **Directional light** | A light so far away that its direction is the same for everything, like the sun    | one `vec3` for the whole scene: `(0.5, 1.0, -0.5)`, normalized |
| **`toLight`**         | The direction from the surface toward the light                                    | `vec3`: `(0, 1, 0)` means the light is straight overhead       |
| **Normal matrix**     | Keeps normals correct when an object is stretched unevenly (not built yet)         | a `mat3`: `transpose(inverse(mat3(model)))`                    |
| **Specular light**    | Shiny highlights (not built yet)                                                   | the small white spot on a shiny apple                          |
| **Roughness**         | How smooth or rough a material is, which changes its highlights (not built yet)    | a `float`: 0 is a mirror, 1 is chalk                           |

The lighting we have now: `color * (brightness + ambient)`

## Shaders and getting data to the GPU

| Word                      | Meaning                                                                                 | Looks like                                                          | In this project                           |
| ------------------------- | --------------------------------------------------------------------------------------- | ------------------------------------------------------------------- | ----------------------------------------- |
| **Shader**                | A small program that runs on the GPU                                                    | a text file with a `void main() { ... }`                            | `data/shaders/`                           |
| **Vertex shader**         | Runs for each vertex and decides where it lands on screen                               | its result: `gl_Position = proj * view * model * position;`         | `triangle.vert`                           |
| **Fragment shader**       | Runs for each pixel a triangle covers and decides its color                             | its result: `outColor = vec4(color, 1.0);`                          | `triangle.frag`                           |
| **SPIR-V (.spv)**         | The compiled form of a shader                                                           | `triangle.frag` becomes `triangle.frag.spv` (not readable text)     | `build/shaders/`                          |
| **Interpolation**         | Blending the three corners' values for each pixel in between                            | halfway between `0.0` and `1.0` is `0.5`                            | `fragUV`, `fragNormal`                    |
| **Location**              | The numbered mailbox a shader input or output uses                                      | `layout(location = 3) in vec3 inNormal;`                            | `layout(location = 3)`                    |
| **Attribute description** | The GPU's map of where each fact is inside a `Vertex`                                   | `{3, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, normal)}`      | `getAttributeDescription()`               |
| **Uniform buffer (UBO)**  | Data sent once per frame, such as the camera and light                                  | `struct { mat4 view; mat4 proj; vec4 lightDirection; }` = 144 bytes | `CameraUBO`                               |
| **Push constants**        | A small amount of data sent for each object                                             | `struct { mat4 model; }` = 64 bytes                                 | `ObjectPushConstants`                     |
| **std140**                | The layout rules for a UBO. A `vec3` starts on a multiple of 16 bytes, so we use `vec4` | `vec4` = 16 bytes, `mat4` = 64 bytes                                | `UniformData.hpp`                         |
| **Descriptor**            | Tells a shader which buffer or texture to use                                           | `layout(set = 1, binding = 0) uniform sampler2D texSampler;`        |                                           |
| **Descriptor set**        | A group of descriptors: set 0 is per frame, set 1 is per material                       | a `VkDescriptorSet`, chosen with `vkCmdBindDescriptorSets`          | `FrameDescriptors`, `MaterialDescriptors` |
| **Stage flags**           | The list of shaders allowed to use a descriptor                                         | `VK_SHADER_STAGE_VERTEX_BIT \| VK_SHADER_STAGE_FRAGMENT_BIT`        | `stageFlags`                              |
| **Material**              | What a surface looks like. For now, its texture                                         | `.material = &avocado.getMaterial()`                                | `MaterialDescriptors`                     |
