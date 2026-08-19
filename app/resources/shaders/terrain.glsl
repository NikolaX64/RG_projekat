//#shader vertex
#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec2 TexCoords;
out vec3 Normal;
out vec3 FragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    FragPos = vec3(model * vec4(aPos, 1.0f));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    TexCoords = aTexCoords;
    gl_Position = projection * view * vec4(FragPos, 1.0f);
}

//#shader fragment
#version 330 core

out vec4 FragColor;

in vec2 TexCoords;
in vec3 FragPos;

uniform sampler2D texture_grass;
uniform sampler2D texture_cobblestone;

void main() {
    vec4 grass_color = texture(texture_grass, TexCoords);
    vec4 cobblestone_color = texture(texture_cobblestone, TexCoords);

    float is_road = step(-5.0f, FragPos.x) * step(FragPos.x, 5.0f);

    vec4 result = mix(grass_color, cobblestone_color, is_road);
    FragColor = result;
}