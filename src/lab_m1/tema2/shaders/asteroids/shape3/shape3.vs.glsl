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

// jakerunzer.com/posts/shader-hash-functions
// hash13
float random3d(vec3 coord) {
    vec3 p3 = fract(coord * 0.1031);
    p3 += dot(p3, p3.zyx + 31.32);
    return fract((p3.x + p3.y) * p3.z);
}

// generates noise
// @param st normalized screen coordinate value
float noise3d(in vec3 st) {
    vec3 i = floor(st);
    vec3 f = fract(st);

    // smooth f
    vec3 sf = smoothstep(0.0, 1.0, f);

    // 8 corners of cube
    float zzz = random3d(i + vec3(0.0, 0.0, 0.0));
    float ozz = random3d(i + vec3(1.0, 0.0, 0.0));
    float zoz = random3d(i + vec3(0.0, 1.0, 0.0));
    float ooz = random3d(i + vec3(1.0, 1.0, 0.0));
    float zzo = random3d(i + vec3(0.0, 0.0, 1.0));
    float ozo = random3d(i + vec3(1.0, 0.0, 1.0));
    float zoo = random3d(i + vec3(0.0, 1.0, 1.0));
    float ooo = random3d(i + vec3(1.0, 1.0, 1.0));

    // x-axis interpolations (4 edges)
    float x00 = mix(zzz, ozz, sf.x);
    float x10 = mix(zoz, ooz, sf.x);
    float x01 = mix(zzo, ozo, sf.x);
    float x11 = mix(zoo, ooo, sf.x);

    // y-axis interpolation (2 faces)
    float y0 = mix(x00, x10, sf.y);
    float y1 = mix(x01, x11, sf.y);

    // z-axis interpolation (1 volume)
    return mix(y0, y1, sf.z);
}

void main() {
    float A = 0.15f;
    float k = 2.00f;
    vec3 pos = in_position + A * noise3d(k * in_position) * in_normal;

    frag_position = pos;
    frag_normal = in_normal;
    frag_texcoord = in_texture_coord;
    frag_color = in_color;

    gl_Position = Projection * View * Model * vec4(pos, 1.0);
}
