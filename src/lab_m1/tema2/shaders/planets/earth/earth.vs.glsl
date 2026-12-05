#version 330

// Input
layout(location = 0) in vec3 in_position;
layout(location = 1) in vec3 in_normal;
layout(location = 2) in vec2 in_texture_coord;
layout(location = 3) in vec3 in_color;

// Uniform matrices
uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

// Output
out vec3 frag_position;
out vec3 frag_normal;
out vec2 frag_texcoord;
out vec3 frag_color;

void main() {
    frag_position = in_position;
    frag_normal = in_normal;
    frag_texcoord = in_texture_coord;
    frag_color = in_color;

    gl_Position = Projection * View * Model * vec4(in_position, 1.0);
}
