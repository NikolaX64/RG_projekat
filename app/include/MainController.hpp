#ifndef MATF_RG_PROJECT_MAINCONTROLLER_HPP
#define MATF_RG_PROJECT_MAINCONTROLLER_HPP

#include <engine/core/Controller.hpp>
#include <engine/graphics/PointShadow.hpp>
#include <engine/graphics/PostProcessor.hpp>
#include <engine/graphics/Terrain.hpp>

namespace app {

enum class PhaseChangeState {
    IDLE,
    WAITING_FOR_TIME_CHANGE,
    WAITING_FOR_LANTERNS
};

class MainController : public engine::core::Controller {
public:
    std::string_view name() const override;

    void resize_post_processing_resolution(int width, int height);

private:
    std::unique_ptr<engine::graphics::PostProcessor> m_post_processor = nullptr;
    std::unique_ptr<engine::graphics::PointShadow> m_point_shadow = nullptr;
    std::unique_ptr<engine::graphics::Terrain> m_terrain = nullptr;

    engine::resources::Shader *m_point_shadow_shader = nullptr;
    engine::resources::Shader *m_point_shadow_depth_shader = nullptr;
    engine::resources::Shader *m_point_shadow_terrain_shader = nullptr;

    unsigned int m_terrain_vao = 0;
    unsigned int m_terrain_vbo = 0;
    unsigned int m_terrain_ebo = 0;

    bool m_cursor_enabled = false;

    PhaseChangeState m_phase_change_state = PhaseChangeState::IDLE;
    bool m_is_day = true;
    bool m_lanterns_on = false;
    bool m_post_processing_enabled = false;
    float m_transition_timer = 0.0f;
    const float m_change_delay = 3.0f;

    unsigned int m_lantern_light_color_selected = 0;
    const glm::vec3 m_lantern_light_positions[8] = {
            glm::vec3(4.0f, 6.0f, -20.0f),
            glm::vec3(4.0f, 6.0f, -6.66f),
            glm::vec3(4.0f, 6.0f, 6.66f),
            glm::vec3(4.0f, 6.0f, 20.0f),
            glm::vec3(-4.0f, 6.0f, -20.0f),
            glm::vec3(-4.0f, 6.0f, -6.66f),
            glm::vec3(-4.0f, 6.0f, 6.66f),
            glm::vec3(-4.0f, 6.0f, 20.0f),
    };
    const glm::vec3 m_lantern_light_colors[6] = {
            glm::vec3(1.0f, 0.7f, 0.3f), glm::vec3(1.0f, 0.05f, 0.6f),
            glm::vec3(0.1f, 1.0f, 0.2f), glm::vec3(0.5f, 0.1f, 1.0f),
            glm::vec3(0.0f, 0.8f, 1.0f), glm::vec3(1.0f, 0.02f, 0.02f)};

    void initialize() override;

    bool loop() override;

    void poll_events() override;

    void draw() override;

    void begin_draw() override;

    void end_draw() override;

    void update() override;

    void terminate() override;

    void draw_lampposts(engine::resources::Shader *shader);

    void draw_houses(engine::resources::Shader *shader);

    void draw_terrain(engine::resources::Shader *shader);

    void draw_skybox();

    void update_camera();

    void handle_transition();

    void draw_regular();

    void draw_post_processed(engine::resources::Shader *post_processing_shader);

    void shadow_depth_pass();

    void setup_lighting_uniforms(engine::resources::Shader *shader);
};

}// namespace app

#endif//MATF_RG_PROJECT_MAINCONTROLLER_HPP