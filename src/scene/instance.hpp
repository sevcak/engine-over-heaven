#pragma once

#include "handles.hpp"

#include <glm/mat4x4.hpp>

/** One placement of a model in the world. Many instances can share the same model. */
struct Instance
{
    /** The model to place. Null marks the instance itself as destroyed. */
    ModelHandle model;
    /** Model-to-world transform. */
    glm::mat4 transform { 1.0f };
};
