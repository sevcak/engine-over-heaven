#include <engine.hpp>

#ifndef ASSETS_PATH
#error "The path to the assets must be set."
#endif

int main(int argc, char *argv[])
{
    Engine engine;

    // The define is an ordinary string literal, so `path` would guess its encoding. Prefixing it
    // with an empty u8 literal makes the whole literal char8_t, which `path` reads as UTF-8.
    engine.init(std::filesystem::path { u8"" ASSETS_PATH });

    engine.run();

    engine.cleanup();

    return 0;
}
