#include "App.hpp"

#include "Profiling.hpp"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <filesystem>
#include <vector>

namespace {
// First indexed mesh: a quad. First triangle (0 -> 1 -> 2), second triangle (2 -> 3 -> 0)
const float ZINDEX                      = 0.0f;
const std::vector<Vertex> QUAD_VERTICES = {
    // clang-format off: keep Quad Vertices Aligned
  
    // {pos}, {color}, {uv}, {normal}
    // World +Y is up on screen (proj flips Y), so the image's top row (v = 0) goes on y = +0.5
    {{-0.5f, -0.5f, ZINDEX}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}, {0.0f,0.0f,1.0f}}, // 0 bottom-left
    {{0.5f, -0.5f, ZINDEX},  {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f,0.0f,1.0f}}, // 1 bottom-right
    {{0.5f, 0.5f, ZINDEX},   {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}, {0.0f,0.0f,1.0f}}, // 2 top-right
    {{-0.5f, 0.5f, ZINDEX},  {1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}, {0.0f,0.0f,1.0f}}, // 3 top-left
    {{0, -0.5, -0.5},        {1, 1, 0},          {0, 1},       {1.0f,0.0f,0.0f}},
    {{0, -0.5, 0.5 },        {0, 1, 1},          {1, 1},       {1.0f,0.0f,0.0f}},
    {{0, 0.5, 0.5  },        {1, 0, 1},          {1, 0},       {1.0f,0.0f,0.0f}},
    {{0, 0.5, -0.5 },        {1, 0.5, 0},        {0, 0},       {1.0f,0.0f,0.0f}},
};
// clang-format on
const std::vector<uint32_t> QUAD_INDICES  = {0, 1, 2, 2, 3, 0, 4, 5, 6, 6, 7, 4};
const std::vector<Vertex> GROUND_VERTICES = {
    // {pos}, {color}, {uv}, {normal}
    {{-5.0f, 0.0f, 5.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 5.0f}, {0.0f, 1.0f, 0.0f}},   // 0 front-left
    {{5.0f, 0.0f, 5.0f}, {1.0f, 1.0f, 1.0f}, {5.0f, 5.0f}, {0.0f, 1.0f, 0.0f}},    // 1 front-right
    {{5.0f, 0.0f, -5.0f}, {1.0f, 1.0f, 1.0f}, {5.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},   // 2 back-right
    {{-5.0f, 0.0f, -5.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},  // 3 back-left
};
const std::vector<uint32_t> GROUND_INDICES = {0, 1, 2, 2, 3, 0};

glm::mat4 makeSunMatrix(const glm::vec3& toLight) {
    const glm::vec3 center(0.0f, 0.0f, 0.0f);
    const glm::vec3 eye  = center + toLight * 10.0f;
    // "Up" is Z, not Y: the sun passes almost straight overhead, where a Y up would make the
    // whole map spin quickly and the shadow edges shimmer. The sun never points along Z.
    const glm::mat4 view = glm::lookAt(eye, center, glm::vec3(0.0f, 0.0f, 1.0f));
    const glm::mat4 proj = glm::ortho(-8.0f, 8.0f, -8.0f, 8.0f, 0.1f, 20.0f);
    return proj * view;
};
}  // namespace

App::App(int width, int height, const char* title)
    : window(width, height, title)
    , context(window, title)
    , mesh(context, QUAD_VERTICES, QUAD_INDICES)
    , groundMesh(context, GROUND_VERTICES, GROUND_INDICES)
    , texture(context, std::filesystem::path(TEXTURE_DIR) / "uv_checker.png")
    // , texture(context, std::filesystem::path(TEXTURE_DIR) / "shiny-silver-fabric.jpg")
    , sampler(context)
    , avocado(context, sampler, std::filesystem::path(MODEL_DIR) / "avocado.glb")
    , material(context, texture, sampler)
    , renderer(context, window, material) {
    // OBJECTS LIST
    objects.insert(
        objects.end(),
        {
            // The ground, just under the lowest cross
            {.mesh     = &groundMesh,
             .material = &material,
             .model    = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.9f, 0.0f))},
            // Object 1:
            {.mesh = &mesh, .material = &material},
            // Object 2:

            {.mesh     = &mesh,        // shape: the vertices to draw
             .material = &material,    // look: texture and shader
             .model    = glm::rotate(  // places it in the world (read inside out)
                 glm::translate(
                     glm::mat4(1.0f),                // identity: no move, turn or scale
                     glm::vec3(1.5f, -0.4f, 0.0f)),  // position: x right, y up, z toward camera
                 glm::radians(-90.0f),               // turn amount (GLM wants radians)
                 glm::vec3(1.0f, 0.0f, 0.0f))},      // hinge: X tilts, Y spins, Z rolls
            // Object 3:
            {.mesh     = &mesh,
             .material = &material,
             .model    = glm::translate(glm::mat4(1.0), glm::vec3(3.0f, 0.0f, 0.0f))},
            // Object 4: the avocado is only 0.06 units tall. Right to left: scale up, then move
            {.mesh     = &avocado.getMesh(),
             .material = &avocado.getMaterial(),
             .model =
                 glm::translate(glm::mat4(1.0f), glm::vec3(1.9f, -0.399f, 0.0f))
                 * glm::rotate(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f))
                 * glm::scale(glm::mat4(1.0f), glm::vec3(10.0f))}});

    // Restore the last run's speed/sensitivity (a missing file just gives the defaults)
    cameraController.applySettings(Settings::load(Settings::defaultPath()));

    // Register all callbacks BEFORE capturing the cursor so no focus/input events are missed
    glfwSetWindowUserPointer(window.handle(), this);

    glfwSetWindowFocusCallback(window.handle(), [](GLFWwindow* w, int focused) {
        auto* app = static_cast<App*>(glfwGetWindowUserPointer(w));
        app->cameraController.onFocusChanged(w, focused == GLFW_TRUE);
    });

    glfwSetFramebufferSizeCallback(window.handle(), [](GLFWwindow* w, int, int) {
        auto* app = static_cast<App*>(glfwGetWindowUserPointer(w));
        app->renderer.onFramebufferResized();
    });

    glfwSetMouseButtonCallback(window.handle(), [](GLFWwindow* w, int button, int action, int) {
        auto* app = static_cast<App*>(glfwGetWindowUserPointer(w));
        app->cameraController.onMouseButton(w, button, action);
    });

    glfwSetScrollCallback(window.handle(), [](GLFWwindow* w, double, double yOffset) {
        auto* app = static_cast<App*>(glfwGetWindowUserPointer(w));
        app->cameraController.onScroll(yOffset);
    });

    /*
     * REMOVED TO DISABLE CAMERA JUMP ON XWAYLAND 
     if (glfwGetWindowAttrib(window.handle(), GLFW_FOCUSED) == GLFW_TRUE) {
         cameraController.capture(window.handle());
     } */
}

void App::run() {
    lastFrameTime = glfwGetTime();  // so the first dt isn't the whole startup time
    while (!glfwWindowShouldClose(window.handle())) {
        {
            PROFILE_SCOPE("events");
            glfwPollEvents();
        }

        const double now = glfwGetTime();
        // Clamp so one long hitch (window drag, debugger pause) can't fling the camera
        const float dt = std::min(static_cast<float>(now - lastFrameTime), MAX_DT);
        lastFrameTime  = now;

        if (input.isDown(window.handle(), Action::Quit)) {
            glfwSetWindowShouldClose(window.handle(), GLFW_TRUE);
        }

        {
            PROFILE_SCOPE("update");
            const int ticks = fixedClock.advance(dt);
            for (int i = 0; i < ticks; ++i) {
                fixedUpdate(fixedClock.step());
            }
            cameraController.update(window.handle(), camera, input, dt);
        }

        {
            PROFILE_SCOPE("draw");
            renderer.drawFrame(makeCamera(), objects);
        }

        PROFILE_FRAME();
    }

    // Remember the tuned speed/sensitivity for next time
    cameraController.currentSettings().save(Settings::defaultPath());
    // GPU must finish before any destructor frees what it is

    context.waitIdle();
}

void App::fixedUpdate(float) {}

CameraUBO App::makeCamera() const {
    const float angle = static_cast<float>(glfwGetTime()) * 0.5f;  // half speed

    CameraUBO ubo{};
    ubo.view = camera.viewMatrix();
    ubo.proj = glm::perspective(glm::radians(45.0f), renderer.aspectRatio(), 0.1f, 100.0f);
    ubo.proj[1][1] *= -1.0f;  // GLM assumes OpenGl (Y up in clip space); Vulkans Y points down
    ubo.lightDirection = glm::vec4(glm::normalize(glm::vec3(cos(angle), sin(angle), 0.3f)),
                                   std::max(static_cast<float>(sin(angle)), 0.0f));

    ubo.lightViewProj = makeSunMatrix(glm::vec3(ubo.lightDirection));
    return ubo;
}

/* 
┌───────┬─────────────┬─────────────┬────────────────────────────┐
│ Angle │ cos (our x) │ sin (our y) │         The sun is         │
├───────┼─────────────┼─────────────┼────────────────────────────┤
│ 0°    │ 1           │ 0           │ at the +X horizon: sunrise │
├───────┼─────────────┼─────────────┼────────────────────────────┤
│ 90°   │ 0           │ 1           │ overhead: noon             │
├───────┼─────────────┼─────────────┼────────────────────────────┤
│ 180°  │ -1          │ 0           │ at the -X horizon: sunset  │
├───────┼─────────────┼─────────────┼────────────────────────────┤
│ 270°  │ 0           │ -1          │ below the ground: night    │
└───────┴─────────────┴─────────────┴────────────────────────────┘ 
*/

/* 
 * sin(angle) is already the suns height
┌────────┬────────────┬──────────────────┐
│ Time   │ sin(angle) │ Strength we want │
├────────┼────────────┼──────────────────┤
│ noon   │ 1          │ 1, full sun      │
├────────┼────────────┼──────────────────┤
│ sunset │ 0          │ 0                │
├────────┼────────────┼──────────────────┤
│ night  │ negative   │ 0, not negative  │
└────────┴────────────┴──────────────────┘ 
*/
