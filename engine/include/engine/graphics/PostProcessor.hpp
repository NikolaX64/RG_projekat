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

private:
    unsigned int m_FBO{0};
    unsigned int m_RBO{0};
    unsigned int m_texture_color_buffer{0};

    unsigned int m_quadVAO{0};
    unsigned int m_quadVBO{0};

    int m_width;
    int m_height;

    void init_framebuffer();

    void init_quad();
};

}

#endif