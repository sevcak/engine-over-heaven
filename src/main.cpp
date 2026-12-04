#include <engine.hpp>

#ifndef ASSETS_PATH
#error "The path to the assets must be set."
#endif

int main(int argc, char *argv[])
{
    Engine engine;

    engine.init(std::filesystem::path { ASSETS_PATH });

    engine.run();

    engine.cleanup();

    return 0;
}
