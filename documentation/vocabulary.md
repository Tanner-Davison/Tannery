# Vocabulary

Plain-language meanings of the words used in this engine. For Vulkan function calls, see
[vulkan-call-dictionary.md](vulkan_definitions/vulkan-call-dictionary.md).

## Shapes

| Word            | Meaning                                                                                | In this project     |
| --------------- | -------------------------------------------------------------------------------------- | ------------------- |
| **Vertex**      | One point of a shape, with all its facts bundled together                              | `Vertex.hpp`        |
| **Position**    | Where a point is                                                                       | `pos`               |
| **Normal**      | Which way the surface faces: a needle sticking straight out of it, 1 long              | `normal`            |
| **UV**          | Which spot on the picture this point uses, from (0, 0) top-left to (1, 1) bottom-right | `uv`                |
| **Index**       | The number of a vertex, so triangles can share vertices                                | `MeshData::indices` |
| **Mesh**        | The vertices and indices that make up one shape                                        | `Mesh.hpp`          |
| **Model**       | A mesh plus its texture and material, loaded from a file                               | `Model.hpp`         |
| **glTF / .glb** | A standard 3D model file. `.glb` packs everything into one file                        | `avocado.glb`       |

## Math

| Word                           | Meaning                                                                          | Example                                          |
| ------------------------------ | -------------------------------------------------------------------------------- | ------------------------------------------------ |
| **Vector**                     | A few numbers together, used for a position, direction or color                  | `glm::vec3`                                      |
| **Direction**                  | Which way something points. Moving it changes nothing                            | a normal, `forward()`                            |
| **Normalize**                  | Make a vector exactly 1 long without changing where it points                    | `normalize(v)`                                   |
| **Dot product**                | Compares two directions (each 1 long): 1 = same way, 0 = sideways, -1 = opposite | `dot(normal, toLight)`                           |
| **Matrix**                     | A grid of numbers that can move, turn and resize points                          | `glm::mat4`                                      |
| **Translate / rotate / scale** | Move / turn / resize                                                             | `translate * rotate * scale`, read right to left |

## Spaces

| Word                  | Meaning                                                        |
| --------------------- | -------------------------------------------------------------- |
| **Local space**       | The object as it was modeled, before it is placed in the world |
| **World space**       | Where things are in the scene                                  |
| **Model matrix**      | Takes local to world                                           |
| **View matrix**       | Takes world to what the camera sees                            |
| **Projection matrix** | Adds perspective, so far things look smaller                   |

## Textures

| Word           | Meaning                                                             | In this project               |
| -------------- | ------------------------------------------------------------------- | ----------------------------- |
| **Texture**    | A picture stored on the GPU                                         | `Texture.hpp`                 |
| **Texel**      | One dot of a texture (a pixel is one dot of the screen)             |                               |
| **Sample**     | Look up the color at a UV spot, often blending nearby texels        | `texture(texSampler, fragUV)` |
| **Sampler**    | The rules for sampling: blending, mipmaps, and UVs outside 0 to 1   | the `sampler` in `App`        |
| **Mipmaps**    | Smaller copies of a texture, used when it is far away               | `Texture.cpp`                 |
| **Unwrapping** | Giving a model UVs, like peeling an orange and laying the skin flat |                               |

## Lighting

| Word                  | Meaning                                                                            |
| --------------------- | ---------------------------------------------------------------------------------- |
| **Diffuse light**     | Light that depends on the angle: facing the light is bright, facing away gets none |
| **Ambient light**     | A small, equal amount of light everywhere, so dark sides are not pure black        |
| **Directional light** | A light so far away that its direction is the same for everything, like the sun    |
| **`toLight`**         | The direction from the surface toward the light                                    |
| **Normal matrix**     | Keeps normals correct when an object is stretched unevenly (not built yet)         |
| **Specular light**    | Shiny highlights (not built yet)                                                   |
| **Roughness**         | How smooth or rough a material is, which changes its highlights (not built yet)    |

The lighting we have now: `color * (brightness + ambient)`

## Shaders and getting data to the GPU

| Word                      | Meaning                                                                                 | In this project                           |
| ------------------------- | --------------------------------------------------------------------------------------- | ----------------------------------------- |
| **Shader**                | A small program that runs on the GPU                                                    | `data/shaders/`                           |
| **Vertex shader**         | Runs for each vertex and decides where it lands on screen                               | `triangle.vert`                           |
| **Fragment shader**       | Runs for each pixel a triangle covers and decides its color                             | `triangle.frag`                           |
| **SPIR-V (.spv)**         | The compiled form of a shader                                                           | `build/shaders/`                          |
| **Interpolation**         | Blending the three corners' values for each pixel in between                            | `fragUV`, `fragNormal`                    |
| **Location**              | The numbered mailbox a shader input or output uses                                      | `layout(location = 3)`                    |
| **Attribute description** | The GPU's map of where each fact is inside a `Vertex`                                   | `getAttributeDescription()`               |
| **Uniform buffer (UBO)**  | Data sent once per frame, such as the camera and light                                  | `CameraUBO`                               |
| **Push constants**        | A small amount of data sent for each object                                             | `ObjectPushConstants`                     |
| **std140**                | The layout rules for a UBO. A `vec3` starts on a multiple of 16 bytes, so we use `vec4` | `UniformData.hpp`                         |
| **Descriptor**            | Tells a shader which buffer or texture to use                                           |                                           |
| **Descriptor set**        | A group of descriptors: set 0 is per frame, set 1 is per material                       | `FrameDescriptors`, `MaterialDescriptors` |
| **Stage flags**           | The list of shaders allowed to use a descriptor                                         | `stageFlags`                              |
| **Material**              | What a surface looks like. For now, its texture                                         | `MaterialDescriptors`                     |
