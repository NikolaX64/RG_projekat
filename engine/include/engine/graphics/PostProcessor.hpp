#ifndef MATF_RG_PROJECT_POSTPROCESSOR_HPP
#define MATF_RG_PROJECT_POSTPROCESSOR_HPP

#include <engine/resources/Shader.hpp>

namespace engine::graphics {

class PostProcessor {
public:
    PostProcessor(const int width, const int height);

    ~PostProcessor();

    void bind_framebuffer();

    void unbind_framebuffer();

    void draw_post_processed(engine::resources::Shader *post_processing_shader);

    void resize(int width, int height);

    void begin();

    void end(engine::resources::Shader *post_processing_shader);

private:
    unsigned int m_fbo{0};
    unsigned int m_rbo{0};
    unsigned int m_texture_color_buffer{0};

    unsigned int m_quad_vao{0};
    unsigned int m_quad_vbo{0};

    int m_width;
    int m_height;

    void init_framebuffer();

    void init_quad();
};

}// namespace engine::graphics

#endif