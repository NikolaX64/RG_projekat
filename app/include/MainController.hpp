#ifndef MATF_RG_PROJECT_MAINCONTROLLER_HPP
#define MATF_RG_PROJECT_MAINCONTROLLER_HPP

#include <engine/core/Controller.hpp>

namespace app {

class MainController : public engine::core::Controller {
    void initialize() override;

    bool loop() override;

    void poll_events() override;

    void draw() override;

    void begin_draw() override;

    void end_draw() override;

    void update() override;

    void draw_lampposts();

    void draw_houses();

    void draw_terrain();

    void draw_skybox();

    void update_camera();

    void check_change_timer();

public:
    std::string_view name() const override;
};

}

#endif //MATF_RG_PROJECT_MAINCONTROLLER_HPP