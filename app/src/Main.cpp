#include <MyApp.hpp>
#include <engine/core/Engine.hpp>
#include <spdlog/spdlog.h>

int main(int argc, char **argv) {
    auto app = std::make_unique<app::MyApp>();
    app->run(argc, argv);

    return 0;
}