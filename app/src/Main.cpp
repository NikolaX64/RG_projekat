#include <engine/core/Engine.hpp>
#include <MyApp.hpp>
#include <iostream>

int main(int argc, char **argv) {
    auto app = std::make_unique<app::MyApp>();

    try { app->run(argc, argv); } catch (engine::util::EngineError error) {
        std::cerr << error.message() << std::endl;
        return 1;
    }

    return 0;
}
