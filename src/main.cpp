#include <engine.hpp>

int main(int argc, char *argv[])
{
    Engine engine;

    engine.init(std::filesystem::path { "../../assets" });

    engine.run();

    engine.cleanup();

    return 0;
}
