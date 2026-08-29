#include <MyApp.hpp>
#include <engine/core/Engine.hpp>
#include <spdlog/spdlog.h>

int main(int argc, char **argv) {
    auto app = std::make_unique<app::MyApp>();

    try {
        app->run(argc, argv);
    } catch (engine::util::EngineError &error) {
        spdlog::error(error.message() + "\n");
        return 1;
    }

    return 0;
}
