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
in vec3 Normal;
in vec3 FragPos;

uniform sampler2D texture_grass;
uniform sampler2D texture_grass_specular;
uniform sampler2D texture_cobblestone;
uniform sampler2D texture_cobblestone_specular;

uniform vec3 view_pos;

uniform vec3 dir_light_color;
uniform vec3 dir_light_direction;
uniform float dir_ambient_intensity;

uniform vec3 lantern_positions[8];
uniform vec3 lantern_light_color;
uniform float lantern_intensity; //zamišljeno da bude ili 0 ili 1, ništa drugo

vec3 calc_dir_light(vec3 normal, vec3 view_dir, vec3 diffuse_color, vec3 specular_color) {
    vec3 light_dir = normalize(-dir_light_direction);

    vec3 ambient = dir_ambient_intensity * dir_light_color * diffuse_color;

    float diff = max(dot(normal, light_dir), 0.0f);
    vec3 diffuse = diff * dir_light_color * diffuse_color;

    vec3 reflect_dir = reflect(-light_dir, normal);
    float spec = pow(max(dot(view_dir, reflect_dir), 0.0), 128.0f);
    vec3 specular = spec * dir_light_color * specular_color;

    return (ambient + diffuse + specular);
}

vec3 calc_point_light(vec3 light_pos, vec3 normal, vec3 frag_pos, vec3 view_dir, vec3 diffuse_color, vec3 specular_color) {
    vec3 light_dir = normalize(light_pos - frag_pos);
    float distance = length(light_pos - frag_pos);

    float constant = 1.0f;
    float linear = 0.14f;
    float quadratic = 0.07f;
    float attenuation = 1.0f / (constant + linear * distance + quadratic * distance * distance);

    vec3 light_color = lantern_light_color;

    float diff = max(dot(normal, light_dir), 0.0f);
    vec3 diffuse = diff * light_color * diffuse_color;

    vec3 reflect_dir = reflect(-light_dir, normal);
    float spec = pow(max(dot(view_dir, reflect_dir), 0.0), 128.0f);
    vec3 specular = spec * dir_light_color * specular_color;

    return (diffuse + specular) * attenuation;
}

void main() {
    vec3 grass_color = vec3(texture(texture_grass, TexCoords));
    vec3 cobblestone_color = vec3(texture(texture_cobblestone, TexCoords));

    vec3 grass_specular = vec3(texture(texture_grass_specular, TexCoords));
    vec3 cobblestone_specular = vec3(texture(texture_cobblestone_specular, TexCoords));

    float is_road = step(-5.0f, FragPos.x) * step(FragPos.x, 5.0f);

    vec3 final_diffuse = mix(grass_color, cobblestone_color, is_road);
    vec3 final_specular = mix(grass_specular, cobblestone_specular, is_road);

    vec3 normal = normalize(Normal);
    vec3 view_dir = normalize(view_pos - FragPos);

    vec3 result_directional = calc_dir_light(normal, view_dir, final_diffuse, final_specular);

    vec3 result_point = vec3(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 8; i++) {
        result_point += calc_point_light(lantern_positions[i], normal, FragPos, view_dir, final_diffuse, final_specular);
    }
    result_point *= lantern_intensity;

    vec3 result = result_directional + result_point;

    FragColor = vec4(result, 1.0f);
}