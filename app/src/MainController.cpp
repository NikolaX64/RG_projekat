#include <MainController.hpp>
#include <thread>
#include <engine/graphics/GraphicsController.hpp>
#include <engine/graphics/OpenGL.hpp>
#include <engine/platform/PlatformController.hpp>
#include <engine/resources/ResourcesController.hpp>
#include <glad/glad.h>

namespace app {

unsigned int g_terrainVAO = 0;
unsigned int g_terrainVBO = 0;
unsigned int g_terrainEBO = 0;

bool g_cursor_enabled = false;
bool g_is_day = true;
bool g_change_in_progress = false;
float g_change_timer = 0.0f;
const float G_CHANGE_DELAY = 3.0f;

glm::vec3 g_lantern_light_positions[8] = {
        glm::vec3(4.0f, 6.0f, -20.0f),
        glm::vec3(4.0f, 6.0f, -6.66f),
        glm::vec3(4.0f, 6.0f, 6.66f),
        glm::vec3(4.0f, 6.0f, 20.0f),
        glm::vec3(-4.0f, 6.0f, -20.0f),
        glm::vec3(-4.0f, 6.0f, -6.66f),
        glm::vec3(-4.0f, 6.0f, 6.66f),
        glm::vec3(-4.0f, 6.0f, 20.0f),
};

class MainPlatformEventObserver : public engine::platform::PlatformEventObserver {
public:
    void on_mouse_move(engine::platform::MousePosition position) override;
};

void MainPlatformEventObserver::on_mouse_move(engine::platform::MousePosition position) {
    auto camera = engine::core::Controller::get<engine::graphics::GraphicsController>()->camera();
    camera->rotate_camera(position.dx, position.dy);
}

void MainController::initialize() {
    engine::graphics::OpenGL::enable_depth_testing();

    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    platform->register_platform_event_observer(std::make_unique<MainPlatformEventObserver>());
    platform->set_enable_cursor(g_cursor_enabled);

    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    graphics->camera()->Position = glm::vec3(0.0f, 2.0f, 0.0f);
    graphics->camera()->Front = glm::vec3(0.0f, 0.0f, -1.0f);
}

bool MainController::loop() {
    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();

    if (platform->key(engine::platform::KeyId::KEY_ESCAPE).is_down()) { return false; }

    return true;
}

void MainController::poll_events() {
    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();

    if (platform->key(engine::platform::KeyId::KEY_F1).state() == engine::platform::Key::State::JustPressed) {
        g_cursor_enabled = !g_cursor_enabled;
        platform->set_enable_cursor(g_cursor_enabled);
    }
    if (platform->key(engine::platform::KeyId::KEY_G).state() == engine::platform::Key::State::JustPressed) {
        if (!g_change_in_progress) {
            g_change_in_progress = true;
            g_change_timer = G_CHANGE_DELAY;
        }
    }

}

void MainController::draw() {
    draw_lampposts();
    draw_houses();
    draw_terrain();
    draw_skybox();
}

void MainController::begin_draw() { engine::graphics::OpenGL::clear_buffers(); }

void MainController::end_draw() {
    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    platform->swap_buffers();
}

void MainController::update() {
    update_camera();
    check_change_timer();
}

void MainController::draw_lampposts() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();

    engine::resources::Model *lamppost = resources->model("lamppost");

    engine::resources::Shader *shader = resources->shader("basic_light");
    shader->use();

    shader->set_vec3("view_pos", graphics->camera()->Position);
    for (int i = 0; i < 8; i++) { shader->set_vec3("lantern_positions[" + std::to_string(i) + "]", g_lantern_light_positions[i]); }

    if (g_is_day) {
        shader->set_vec3("dir_light_color", glm::vec3(1.0f, 0.95f, 0.9f));
        shader->set_vec3("dir_light_direction", glm::vec3(-1.0f, -0.5f, -0.2f));
        shader->set_float("dir_ambient_intensity", 0.25f);
        shader->set_float("lantern_intensity", 0.0f);
    } else {
        shader->set_vec3("dir_light_color", glm::vec3(0.78f, 0.84f, 1.0f));
        shader->set_vec3("dir_light_direction", glm::vec3(0.05f, -1.0f, 0.2f));
        shader->set_float("dir_ambient_intensity", 0.05f);
        shader->set_float("lantern_intensity", 1.0f);
    }

    // lampe sa jedne strane
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(4.0f, 0.0f, -20.0f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    shader->set_mat4("model", model);
    lamppost->draw(shader);

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(4.0f, 0.0f, -6.66f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("model", model);
    lamppost->draw(shader);

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(4.0f, 0.0f, 6.66f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("model", model);
    lamppost->draw(shader);

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(4.0f, 0.0f, 20.0f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("model", model);
    lamppost->draw(shader);

    // lampe sa druge strane
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-4.0f, 0.0f, -20.0f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("model", model);
    lamppost->draw(shader);
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-4.0f, 0.0f, -6.66f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("model", model);
    lamppost->draw(shader);

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-4.0f, 0.0f, 6.66f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("model", model);
    lamppost->draw(shader);

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-4.0f, 0.0f, 20.0f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("model", model);
    lamppost->draw(shader);
}

void MainController::draw_houses() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();

    engine::resources::Model *house = resources->model("house");

    engine::resources::Shader *shader = resources->shader("basic_light");
    shader->use();

    shader->set_vec3("view_pos", graphics->camera()->Position);
    for (int i = 0; i < 8; i++) { shader->set_vec3("lantern_positions[" + std::to_string(i) + "]", g_lantern_light_positions[i]); }

    if (g_is_day) {
        shader->set_vec3("dir_light_color", glm::vec3(1.0f, 0.95f, 0.9f));
        shader->set_vec3("dir_light_direction", glm::vec3(0.0f, -1.2f, -0.8f));
        shader->set_float("dir_ambient_intensity", 0.25f);
        shader->set_float("lantern_intensity", 0.0f);
    } else {
        shader->set_vec3("dir_light_color", glm::vec3(0.78f, 0.84f, 1.0f));
        shader->set_vec3("dir_light_direction", glm::vec3(0.05f, -1.0f, 0.2f));
        shader->set_float("dir_ambient_intensity", 0.05f);
        shader->set_float("lantern_intensity", 1.0f);
    }

    // kuce sa jedne strane
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(10.0f, 3.01f, -15.0f));
    model = glm::scale(model, glm::vec3(0.7f));
    model = glm::rotate(model, glm::radians(15.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    shader->set_mat4("model", model);
    house->draw(shader);

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(10.0f, 3.01f, 0.0f));
    model = glm::scale(model, glm::vec3(0.7f));
    model = glm::rotate(model, glm::radians(-10.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    shader->set_mat4("model", model);
    house->draw(shader);

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(9.0f, 3.01f, 15.0f));
    model = glm::scale(model, glm::vec3(0.7f));
    //model = glm::rotate(model, glm::radians(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    shader->set_mat4("model", model);
    house->draw(shader);

    // kuce sa druge strane
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-10.0f, 3.01f, -7.5f));
    model = glm::scale(model, glm::vec3(0.7f));
    model = glm::rotate(model, glm::radians(170.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    shader->set_mat4("model", model);
    house->draw(shader);

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-9.0f, 3.01f, 7.5f));
    model = glm::scale(model, glm::vec3(0.7f));
    model = glm::rotate(model, glm::radians(192.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    shader->set_mat4("model", model);
    house->draw(shader);
}

void MainController::draw_terrain() {
    if (g_terrainVAO == 0) {
        float terrain_size = 25.0f;
        float texture_repeat = 10.0f;

        float vertices[] = {
                //position                        //normal            //texture
                -terrain_size, 0.0f, -terrain_size, 0.0f, 1.0f, 0.0f, 0.0f, texture_repeat,
                -terrain_size, 0.0f, terrain_size, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                terrain_size, 0.0f, terrain_size, 0.0f, 1.0f, 0.0f, texture_repeat, 0.0f,
                terrain_size, 0.0f, -terrain_size, 0.0f, 1.0f, 0.0f, texture_repeat, texture_repeat
        };

        unsigned int indices[] = {
                0, 1, 2,
                0, 2, 3
        };

        glGenVertexArrays(1, &g_terrainVAO);
        glGenBuffers(1, &g_terrainVBO);
        glGenBuffers(1, &g_terrainEBO);

        glBindVertexArray(g_terrainVAO);

        glBindBuffer(GL_ARRAY_BUFFER, g_terrainVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_terrainEBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(0));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(6 * sizeof(float)));
    }

    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();

    engine::resources::Shader *shader = resources->shader("terrain");
    shader->use();

    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    shader->set_mat4("model", glm::mat4(1.0f));

    glActiveTexture(GL_TEXTURE0);
    auto grass_texture = resources->texture("grass");
    glBindTexture(GL_TEXTURE_2D, grass_texture->id());

    glActiveTexture(GL_TEXTURE1);
    auto cobblestone_texture = resources->texture("cobblestone");
    glBindTexture(GL_TEXTURE_2D, cobblestone_texture->id());

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    shader->set_int("texture_grass", 0);
    shader->set_int("texture_cobblestone", 1);

    glBindVertexArray(g_terrainVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

    glBindVertexArray(0);
}

void MainController::draw_skybox() {
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    auto shader = engine::core::Controller::get<engine::resources::ResourcesController>()->shader("skybox");
    auto skybox_cube = static_cast<engine::resources::Skybox *>(nullptr);
    if (g_is_day) { skybox_cube = engine::core::Controller::get<engine::resources::ResourcesController>()->skybox("skybox_day"); } else { skybox_cube = engine::core::Controller::get<engine::resources::ResourcesController>()->skybox("skybox_night"); }

    graphics->draw_skybox(shader, skybox_cube);
}

void MainController::update_camera() {
    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    auto camera = graphics->camera();
    float dt = platform->dt();

    if (platform->key(engine::platform::KeyId::KEY_W).is_down()) { camera->move_camera(engine::graphics::Camera::Movement::FORWARD, 2 * dt); }
    if (platform->key(engine::platform::KeyId::KEY_A).is_down()) { camera->move_camera(engine::graphics::Camera::Movement::LEFT, 2 * dt); }
    if (platform->key(engine::platform::KeyId::KEY_S).is_down()) { camera->move_camera(engine::graphics::Camera::Movement::BACKWARD, 2 * dt); }
    if (platform->key(engine::platform::KeyId::KEY_D).is_down()) { camera->move_camera(engine::graphics::Camera::Movement::RIGHT, 2 * dt); }
    if (platform->key(engine::platform::KeyId::KEY_SPACE).is_down()) { camera->move_camera(engine::graphics::Camera::Movement::UP, 2 * dt); }
    if (platform->key(engine::platform::KeyId::KEY_LEFT_CONTROL).is_down()) { camera->move_camera(engine::graphics::Camera::Movement::DOWN, 2 * dt); }
}

void MainController::check_change_timer() {
    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    float dt = platform->dt();

    if (g_change_in_progress) {
        g_change_timer -= dt;
        if (g_change_timer <= 0.0f) {
            g_is_day = !g_is_day;
            g_change_in_progress = false;
        }
    }
}

std::string_view MainController::name() const { return "app::MainController"; }

}