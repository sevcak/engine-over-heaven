#include <camera/camera.hpp>

#include <cmath>

#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/transform.hpp>

glm::mat4 Camera::get_view_matrix() const
{
    const glm::mat4 camera_translation = glm::translate(glm::mat4(1.0f), position);
    const glm::mat4 camera_rotation = get_rotation_matrix();

    return glm::inverse(camera_translation * camera_rotation);
}

glm::mat4 Camera::get_rotation_matrix() const
{
    const glm::quat pitch_rotation = glm::angleAxis(pitch, glm::vec3 { 1.0f, 0.0f, 0.0f });
    const glm::quat yaw_rotation = glm::angleAxis(yaw, glm::vec3 { 0.0f, -1.0f, 0.0f });

    return glm::toMat4(yaw_rotation) * glm::toMat4(pitch_rotation);
}

glm::vec3 Camera::get_forward_vector() const
{
    const glm::mat4 rotation = get_rotation_matrix();
    return glm::vec3(rotation * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f));
}

glm::vec3 Camera::get_right_vector() const
{
    const glm::mat4 rotation = get_rotation_matrix();
    return glm::vec3(rotation * glm::vec4(1.0f, 0.0f, 0.0f, 0.0f));
}

glm::vec3 Camera::get_up_vector() const
{
    const glm::mat4 rotation = get_rotation_matrix();
    return glm::vec3(rotation * glm::vec4(0.0f, 1.0f, 0.0f, 0.0f));
}

glm::mat4 perspective_reverse_z(f32 fov_y, f32 aspect, f32 near_plane)
{
    const f32 focal_length = 1.0f / std::tan(fov_y * 0.5f);

    // GLM is column-major: m[column][row].
    glm::mat4 m(0.0f);
    m[0][0] = focal_length / aspect;
    // Negative to flip Y for Vulkan.
    m[1][1] = -focal_length;
    // The limit of the reverse-Z matrix as far goes to infinity: z_clip = near_plane, w_clip =
    // -z_view, so depth = near_plane / -z_view.
    m[2][3] = -1.0f;
    m[3][2] = near_plane;
    return m;
}
