//#shader vertex
#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} vs_out;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;

void main() {
    vs_out.FragPos = vec3(model * vec4(aPos, 1.0f));
    vs_out.Normal = transpose(inverse(mat3(model))) * aNormal;
    vs_out.TexCoords = aTexCoords;
    gl_Position = projection * view * model * vec4(aPos, 1.0f);
}

//#shader fragment
#version 330 core

in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} fs_in;

out vec4 FragColor;

uniform sampler2D texture_grass;
uniform sampler2D texture_grass_specular;
uniform sampler2D texture_cobblestone;
uniform sampler2D texture_cobblestone_specular;
uniform samplerCube depth_map;

uniform vec3 dir_light_color;
uniform vec3 dir_light_direction;
uniform float dir_ambient_intensity;

uniform vec3 lantern_positions[8];
uniform vec3 lantern_light_color;
uniform float lantern_intensity;

uniform vec3 light_pos;
uniform vec3 view_pos;

uniform float far_plane;
uniform bool shadows;

vec3 sampling_grid[20] = vec3[](
vec3(1, 1, 1), vec3(1, -1, 1), vec3(-1, -1, 1), vec3(-1, 1, 1),
vec3(1, 1, -1), vec3(1, -1, -1), vec3(-1, -1, -1), vec3(-1, 1, -1),
vec3(1, 1, 0), vec3(1, -1, 0), vec3(-1, -1, 0), vec3(-1, 1, 0),
vec3(1, 0, 1), vec3(-1, 0, 1), vec3(1, 0, -1), vec3(-1, 0, -1),
vec3(0, 1, 1), vec3(0, -1, 1), vec3(0, -1, -1), vec3(0, 1, -1)
);

float shadow_calculation(vec3 frag_pos) {
    vec3 frag_to_light = frag_pos - light_pos;
    float current_depth = length(frag_to_light);

    if (current_depth >= far_plane) {
        return 0.0f;
    }

    float shadow = 0.0f;
    float bias = 0.15f;
    int samples = 20;

    float view_distance = length(view_pos - frag_pos);
    float disk_radius = (1.0 + (view_distance / far_plane)) / 25.0f;

    for (int i = 0; i < samples; ++i) {
        float closest_depth = texture(depth_map, frag_to_light + sampling_grid[i] * disk_radius).r;
        closest_depth *= far_plane;
        if (current_depth - bias > closest_depth) {
            shadow += 1.0f;
        }
    }
    shadow /= float(samples);

    return shadow;
}

vec3 calc_dir_light(vec3 normal, vec3 view_dir, vec3 diffuse_color, vec3 specular_color) {
    vec3 light_dir = normalize(-dir_light_direction);

    vec3 ambient = dir_ambient_intensity * dir_light_color * diffuse_color;

    float diff = max(dot(normal, light_dir), 0.0f);
    vec3 diffuse = diff * dir_light_color * diffuse_color;

    vec3 reflect_dir = reflect(-light_dir, normal);
    float spec = pow(max(dot(view_dir, reflect_dir), 0.0), 32.0f);
    vec3 specular = spec * dir_light_color * specular_color;

    return (ambient + diffuse + specular);
}

vec3 calc_point_light(vec3 light_pos_arg, vec3 normal, vec3 frag_pos, vec3 view_dir, vec3 diffuse_color, vec3 specular_color) {
    vec3 light_dir = normalize(light_pos_arg - frag_pos);
    float distance = length(light_pos_arg - frag_pos);

    float constant = 1.0f;
    float linear = 0.09f; // 0.045f; // 0.14f;
    float quadratic = 0.015f; // 0.0075f; // 0.07f;
    float attenuation = 1.0f / (constant + linear * distance + quadratic * distance * distance);

    vec3 light_color = lantern_light_color;

    float diff = max(dot(normal, light_dir), 0.0f);
    vec3 diffuse = diff * light_color * diffuse_color;

    vec3 reflect_dir = reflect(-light_dir, normal);
    float spec = pow(max(dot(view_dir, reflect_dir), 0.0), 32.0f);
    vec3 specular = spec * light_color * specular_color;

    float shadow = 0.0f;
    if (shadows && all(equal(light_pos_arg, light_pos))) {
        shadow = shadow_calculation(frag_pos);
    }

    return (diffuse + specular) * attenuation * (1.0f - shadow);
}

void main() {
    vec3 grass_color = vec3(texture(texture_grass, fs_in.TexCoords));
    vec3 cobblestone_color = vec3(texture(texture_cobblestone, fs_in.TexCoords));

    vec3 grass_specular = vec3(texture(texture_grass_specular, fs_in.TexCoords));
    vec3 cobblestone_specular = vec3(texture(texture_cobblestone_specular, fs_in.TexCoords));

    float is_road = step(-5.0f, fs_in.FragPos.x) * step(fs_in.FragPos.x, 5.0f);

    vec3 final_diffuse = mix(grass_color, cobblestone_color, is_road);
    vec3 final_specular = mix(grass_specular, cobblestone_specular, is_road);

    vec3 normal = normalize(fs_in.Normal);
    vec3 view_dir = normalize(view_pos - fs_in.FragPos);

    vec3 result_directional = calc_dir_light(normal, view_dir, final_diffuse, final_specular);

    vec3 result_point = vec3(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 8; i++) {
        result_point += calc_point_light(lantern_positions[i], normal, fs_in.FragPos, view_dir, final_diffuse, final_specular);
    }
    result_point *= lantern_intensity;

    vec3 result = result_directional + result_point;

    FragColor = vec4(result, 1.0f);
}

