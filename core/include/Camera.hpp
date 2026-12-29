#pragma once
#include <glm/glm.hpp>

// First-person fly camera. Pure state + math: knows nothing about GLFW or Vulkan.
//  (X, Y, Z) - for Quick Reference
// THE WORLD FROM ABOVE (you stand at the +, and +Y points up at you)
//
//               -Z   yaw = -90 deg (-pi/2)
//                |
//      -X -------+------- +X   yaw = 0
//                |
//               +Z   yaw = +90 deg (+pi/2)
//
// WORDS TO KNOW
//     vector            a few numbers kept together; glm::vec3 holds x, y, z
//     direction vector  which way to go, as steps along each axis: (0, 0, -1) = 1 step toward -Z
//     unit vector       a direction vector that is exactly 1 long
//     forward vector    the unit vector pointing where the camera looks
//
// A position and a direction are both glm::vec3, but one is a PLACE and the other a WAY TO GO.
// C++ can't tell them apart, so the variable name is the only clue.
class Camera {
public:
    // Angles are in radians
    Camera(glm::vec3 pPosition, float pYaw, float pPitch);

    // Moves pDistance along pLocalDir, given in camera space: x = right, y = up, z = forward.
    //
    //     new position = position + direction * distance
    //     (0, 0, 5) facing (0, 0, -1), 2 units forward  ->  (0, 0, 3)
    void move(glm::vec3 pLocalDir, float pDistance);

    // Adds to the angles (radians). Pitch is clamped so the camera can't flip over.
    void rotate(float pDeltaYaw, float pDeltaPitch);

    // The forward vector, built from yaw and pitch. Always 1 long, so forward * 5 is 5 units.
    //
    //     x = cos(yaw) * cos(pitch)    along the ground, shortened by the tilt
    //     y = sin(pitch)               height
    //     z = sin(yaw) * cos(pitch)    along the ground, shortened by the tilt
    glm::vec3 forward() const;

    // World space -> camera space, for the vertex shader
    glm::mat4 viewMatrix() const;

    glm::vec3 getPosition() const { return position; }

    float getYaw() const { return yaw; }

    float getPitch() const { return pitch; }

private:
    glm::vec3 position = glm::vec3(0.0f);  // world space
    float yaw          = 0.0f;             // radians, left/right
    float pitch        = 0.0f;             // radians, up/down
};
