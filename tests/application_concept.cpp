/**
 * @file
 * Compile-time checks of the `Application` concept: which application types `run_app()` accepts and
 * which it rejects. There is nothing to run; if this file compiles, the checks pass.
 */

#include <engine/engine.hpp>
#include <renderer/frame_context.hpp>
#include <renderer/frame_inputs.hpp>

#include <optional>

namespace
{

// The callbacks are never called. They have empty bodies only because the editor flags every
// function without a definition.
struct ValidApp
{
    void init(Engine &) {}
    void event(Engine &, const SDL_Event &) {}
    FrameInputs update(Engine &, const FrameContext &) { return {}; }
    void ui(Engine &) {}
    void shutdown(Engine &) {}
};

static_assert(Application<ValidApp>);

// Most types below derive from `ValidApp` and redeclare one callback. The redeclaration hides the
// inherited one, so each type differs from a valid application in exactly one way.

// ---- Accepted variations ----

struct InheritedCallbacks : ValidApp
{
};

struct ConstCallbacks
{
    void init(Engine &) const {}
    void event(Engine &, const SDL_Event &) const {}
    FrameInputs update(Engine &, const FrameContext &) const { return {}; }
    void ui(Engine &) const {}
    void shutdown(Engine &) const {}
};

struct StaticCallbacks
{
    static void init(Engine &) {}
    static void event(Engine &, const SDL_Event &) {}
    static FrameInputs update(Engine &, const FrameContext &) { return {}; }
    static void ui(Engine &) {}
    static void shutdown(Engine &) {}
};

struct ConstEngine : ValidApp
{
    void ui(const Engine &) {}
};

struct EventByValue : ValidApp
{
    void event(Engine &, SDL_Event) {}
};

struct FrameContextByValue : ValidApp
{
    FrameInputs update(Engine &, FrameContext) { return {}; }
};

struct DefaultedExtraParameter : ValidApp
{
    void init(Engine &, int = 0) {}
};

static_assert(Application<InheritedCallbacks>);
static_assert(Application<ConstCallbacks>);
static_assert(Application<StaticCallbacks>);
static_assert(Application<ConstEngine>);
static_assert(Application<EventByValue>);
static_assert(Application<FrameContextByValue>);
static_assert(Application<DefaultedExtraParameter>);

// ---- Missing callbacks ----

struct Empty
{
};

struct MissingInit
{
    void event(Engine &, const SDL_Event &) {}
    FrameInputs update(Engine &, const FrameContext &) { return {}; }
    void ui(Engine &) {}
    void shutdown(Engine &) {}
};

struct MissingEvent
{
    void init(Engine &) {}
    FrameInputs update(Engine &, const FrameContext &) { return {}; }
    void ui(Engine &) {}
    void shutdown(Engine &) {}
};

struct MissingUpdate
{
    void init(Engine &) {}
    void event(Engine &, const SDL_Event &) {}
    void ui(Engine &) {}
    void shutdown(Engine &) {}
};

struct MissingUI
{
    void init(Engine &) {}
    void event(Engine &, const SDL_Event &) {}
    FrameInputs update(Engine &, const FrameContext &) { return {}; }
    void shutdown(Engine &) {}
};

struct MissingShutdown
{
    void init(Engine &) {}
    void event(Engine &, const SDL_Event &) {}
    FrameInputs update(Engine &, const FrameContext &) { return {}; }
    void ui(Engine &) {}
};

static_assert(!Application<Empty>);
static_assert(!Application<MissingInit>);
static_assert(!Application<MissingEvent>);
static_assert(!Application<MissingUpdate>);
static_assert(!Application<MissingUI>);
static_assert(!Application<MissingShutdown>);

// ---- Event and frame context must be accepted as const ----

struct EventNonConstRef : ValidApp
{
    void event(Engine &, SDL_Event &) {}
};

struct EventRvalueRef : ValidApp
{
    void event(Engine &, SDL_Event &&) {}
};

struct UpdateNonConstRef : ValidApp
{
    FrameInputs update(Engine &, FrameContext &) { return {}; }
};

struct UpdateRvalueRef : ValidApp
{
    FrameInputs update(Engine &, FrameContext &&) { return {}; }
};

static_assert(!Application<EventNonConstRef>);
static_assert(!Application<EventRvalueRef>);
static_assert(!Application<UpdateNonConstRef>);
static_assert(!Application<UpdateRvalueRef>);

// ---- Engine must be taken by lvalue reference ----

struct InitEngineByValue : ValidApp
{
    void init(Engine) {}
};

struct EventEngineByValue : ValidApp
{
    void event(Engine, const SDL_Event &) {}
};

struct UpdateEngineByValue : ValidApp
{
    FrameInputs update(Engine, const FrameContext &) { return {}; }
};

struct UIEngineByValue : ValidApp
{
    void ui(Engine) {}
};

struct ShutdownEngineByValue : ValidApp
{
    void shutdown(Engine) {}
};

struct EnginePointer : ValidApp
{
    void init(Engine *) {}
};

struct EngineRvalueRef : ValidApp
{
    void init(Engine &&) {}
};

static_assert(!Application<InitEngineByValue>);
static_assert(!Application<EventEngineByValue>);
static_assert(!Application<UpdateEngineByValue>);
static_assert(!Application<UIEngineByValue>);
static_assert(!Application<ShutdownEngineByValue>);
static_assert(!Application<EnginePointer>);
static_assert(!Application<EngineRvalueRef>);

// ---- Wrong parameter lists ----

struct InitNoParameters : ValidApp
{
    void init() {}
};

struct EventWithoutEvent : ValidApp
{
    void event(Engine &) {}
};

struct UpdateWithoutFrameContext : ValidApp
{
    FrameInputs update(Engine &) { return {}; }
};

struct UINoParameters : ValidApp
{
    void ui() {}
};

struct ShutdownNoParameters : ValidApp
{
    void shutdown() {}
};

struct EventSwappedParameters : ValidApp
{
    void event(const SDL_Event &, Engine &) {}
};

struct UpdateSwappedParameters : ValidApp
{
    FrameInputs update(const FrameContext &, Engine &) { return {}; }
};

struct ExtraParameter : ValidApp
{
    void ui(Engine &, const FrameContext &) {}
};

static_assert(!Application<InitNoParameters>);
static_assert(!Application<EventWithoutEvent>);
static_assert(!Application<UpdateWithoutFrameContext>);
static_assert(!Application<UINoParameters>);
static_assert(!Application<ShutdownNoParameters>);
static_assert(!Application<EventSwappedParameters>);
static_assert(!Application<UpdateSwappedParameters>);
static_assert(!Application<ExtraParameter>);

// ---- Wrong return types ----

struct InitReturnsBool : ValidApp
{
    bool init(Engine &) { return true; }
};

struct EventReturnsBool : ValidApp
{
    bool event(Engine &, const SDL_Event &) { return true; }
};

struct UIReturnsBool : ValidApp
{
    bool ui(Engine &) { return true; }
};

struct ShutdownReturnsBool : ValidApp
{
    bool shutdown(Engine &) { return true; }
};

struct UpdateReturnsVoid : ValidApp
{
    void update(Engine &, const FrameContext &) {}
};

struct UpdateReturnsReference : ValidApp
{
    FrameInputs inputs;
    const FrameInputs &update(Engine &, const FrameContext &) { return inputs; }
};

struct UpdateReturnsOptional : ValidApp
{
    std::optional<FrameInputs> update(Engine &, const FrameContext &) { return {}; }
};

static_assert(!Application<InitReturnsBool>);
static_assert(!Application<EventReturnsBool>);
static_assert(!Application<UIReturnsBool>);
static_assert(!Application<ShutdownReturnsBool>);
static_assert(!Application<UpdateReturnsVoid>);
static_assert(!Application<UpdateReturnsReference>);
static_assert(!Application<UpdateReturnsOptional>);

// ---- Callbacks that exist but can't be called on an `App &` ----

struct PrivateCallback : ValidApp
{
private:
    void init(Engine &) {}
};

struct DeletedCallback : ValidApp
{
    void init(Engine &) = delete;
};

struct RvalueOnlyCallback : ValidApp
{
    void init(Engine &) && {}
};

static_assert(!Application<PrivateCallback>);
static_assert(!Application<DeletedCallback>);
static_assert(!Application<RvalueOnlyCallback>);

// A const application can't run non-const callbacks, but it can run const ones.
static_assert(!Application<const ValidApp>);
static_assert(Application<const ConstCallbacks>);

// ---- Types that aren't applications at all ----

static_assert(!Application<int>);
static_assert(!Application<void>);
static_assert(!Application<ValidApp *>);

} // namespace
