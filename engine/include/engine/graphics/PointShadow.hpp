#ifndef MATF_RG_PROJECT_POINTSHADOW_HPP
#define MATF_RG_PROJECT_POINTSHADOW_HPP
#include <engine/resources/Mesh.hpp>

namespace engine::graphics {

class PointShadow {
public:
    PointShadow(unsigned int shadow_resolution, float near_plane, float far_plane);

    void bind_framebuffer();

    void unbind_framebuffer();

    void prepare_shader(engine::resources::Shader *point_shadow_shader, const glm::vec3 &light_pos);

    void bind_cubemap_texture(unsigned int texture_unit = 0);

    void terminate();

private:
    unsigned int m_depth_cubemap{0};
    unsigned int m_depth_map_fbo{0};

    unsigned int m_shadow_resolution{1024};
    float m_near_plane{1.0f};
    float m_far_plane{25.0f};

    void init_depth_cubemap();
};

}

#endif