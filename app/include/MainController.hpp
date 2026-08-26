#ifndef MATF_RG_PROJECT_MAINCONTROLLER_HPP
#define MATF_RG_PROJECT_MAINCONTROLLER_HPP

#include <engine/core/Controller.hpp>
#include <engine/graphics/PostProcessor.hpp>
#include <engine/graphics/PointShadow.hpp>

namespace app {

class MainController : public engine::core::Controller {
public:
    std::string_view name() const override;

private:
    std::unique_ptr<engine::graphics::PostProcessor> m_post_processor{nullptr};

    std::unique_ptr<engine::graphics::PointShadow> m_point_shadow{nullptr};

    void initialize() override;

    bool loop() override;

    void poll_events() override;

    void draw() override;

    void begin_draw() override;

    void end_draw() override;

    void update() override;

    void draw_lampposts(engine::resources::Shader *shader);

    void draw_houses(engine::resources::Shader *shader);

    void draw_terrain(engine::resources::Shader *shader);

    void draw_skybox();

    void update_camera();

    void handle_transition();

    void draw_regular();

    void draw_post_processed();

    void shadow_depth_pass();
};

}

#endif //MATF_RG_PROJECT_MAINCONTROLLER_HPP