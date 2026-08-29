#include <engine/graphics/PointShadow.hpp>
#include <engine/platform/PlatformController.hpp>
#include <engine/resources/Shader.hpp>
#include <glad/glad.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <vector>

engine::graphics::PointShadow::PointShadow(unsigned int shadow_resolution, float near_plane, float far_plane) {
    m_shadow_resolution = shadow_resolution;
    m_near_plane = near_plane;
    m_far_plane = far_plane;

    init_depth_cubemap();
}

engine::graphics::PointShadow::~PointShadow() {
    if (m_depth_cubemap) {
        glDeleteTextures(1, &m_depth_cubemap);
    }
    if (m_depth_map_fbo) {
        glDeleteFramebuffers(1, &m_depth_map_fbo);
    }
}

void engine::graphics::PointShadow::bind_framebuffer() {
    glViewport(0, 0, m_shadow_resolution, m_shadow_resolution);
    glBindFramebuffer(GL_FRAMEBUFFER, m_depth_map_fbo);
    glClear(GL_DEPTH_BUFFER_BIT);
}

void engine::graphics::PointShadow::unbind_framebuffer() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    glViewport(0, 0, platform->window()->width(), platform->window()->height());
}

void engine::graphics::PointShadow::prepare_shader(engine::resources::Shader *point_shadow_shader, const glm::vec3 &light_pos) {
    point_shadow_shader->use();

    glm::mat4 shadow_projection = glm::perspective(glm::radians(90.0f), 1.0f, m_near_plane, m_far_plane);

    std::vector<glm::mat4> shadow_transforms;
    shadow_transforms.push_back(shadow_projection * glm::lookAt(light_pos, light_pos + glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f)));
    shadow_transforms.push_back(shadow_projection * glm::lookAt(light_pos, light_pos + glm::vec3(-1.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f)));
    shadow_transforms.push_back(shadow_projection * glm::lookAt(light_pos, light_pos + glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)));
    shadow_transforms.push_back(shadow_projection * glm::lookAt(light_pos, light_pos + glm::vec3(0.0f, -1.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f)));
    shadow_transforms.push_back(shadow_projection * glm::lookAt(light_pos, light_pos + glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, -1.0f, 0.0f)));
    shadow_transforms.push_back(shadow_projection * glm::lookAt(light_pos, light_pos + glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, -1.0f, 0.0f)));

    for (int i = 0; i < 6; ++i) {
        point_shadow_shader->set_mat4("shadow_matrices[" + std::to_string(i) + "]", shadow_transforms[i]);
    }
    point_shadow_shader->set_float("far_plane", m_far_plane);
    point_shadow_shader->set_vec3("light_pos", light_pos);
}

void engine::graphics::PointShadow::bind_cubemap_texture(unsigned int texture_unit) {
    glActiveTexture(GL_TEXTURE0 + texture_unit);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_depth_cubemap);
}

void engine::graphics::PointShadow::init_depth_cubemap() {
    glGenFramebuffers(1, &m_depth_map_fbo);

    glGenTextures(1, &m_depth_cubemap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_depth_cubemap);

    for (int i = 0; i < 6; ++i) {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT, m_shadow_resolution, m_shadow_resolution, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    glBindFramebuffer(GL_FRAMEBUFFER, m_depth_map_fbo);
    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, m_depth_cubemap, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
