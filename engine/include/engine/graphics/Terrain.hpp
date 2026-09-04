#ifndef MATF_RG_PROJECT_TERRAIN_HPP
#define MATF_RG_PROJECT_TERRAIN_HPP

namespace engine::graphics {

class Terrain {
public:
    Terrain(float size = 25.0f, float tex_repeat = 10.0f);

    void draw();

    void terminate();

private:
    unsigned int m_vao = 0;
    unsigned int m_vbo = 0;
    unsigned int m_ebo = 0;
};

}

#endif