#include <engine/engine.hpp>

#include "demo_app.hpp"

#ifndef ASSETS_PATH
#error "The path to the assets must be set."
#endif

int main()
{
    EngineConfig config;
    config.title = "Engine Over Heaven Demo";

    DemoApp app;
    return run_app(config, app);
}
