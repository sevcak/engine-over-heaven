#pragma once

/**
 * @file
 * Handles to the models and instances owned by the engine. A handle is a plain index that owns
 * nothing, so copying one is free and dropping one destroys nothing.
 */

#include <core/types.hpp>

#include <limits>

/** The index of a null handle. Never a valid slot. */
constexpr u32 NULL_HANDLE_INDEX = std::numeric_limits<u32>::max();

/** Refers to a model in `Engine::models`. Null by default. */
struct ModelHandle
{
    /** Slot in `Engine::models`, or `NULL_HANDLE_INDEX`. */
    u32 index { NULL_HANDLE_INDEX };

    /**
     * @brief Reports whether this handle refers to no model at all.
     *
     * A handle that isn't null can still refer to a destroyed model. Use `Engine::is_alive()` to
     * check for that.
     */
    [[nodiscard]] bool is_null() const { return index == NULL_HANDLE_INDEX; }
};

/** Refers to an instance in `Engine::instances`. Null by default. */
struct InstanceHandle
{
    /** Slot in `Engine::instances`, or `NULL_HANDLE_INDEX`. */
    u32 index { NULL_HANDLE_INDEX };

    /**
     * @brief Reports whether this handle refers to no instance at all.
     *
     * A handle that isn't null can still refer to a destroyed instance. Use `Engine::is_alive()` to
     * check for that.
     */
    [[nodiscard]] bool is_null() const { return index == NULL_HANDLE_INDEX; }
};
