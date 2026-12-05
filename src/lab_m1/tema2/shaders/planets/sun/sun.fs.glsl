#version 330

// Input
in vec3 frag_position;
in vec3 frag_normal;
in vec2 frag_texcoord;
in vec3 frag_color;

// Uniform properties
uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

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
    // scale by 5 to have more unit cubes to work with
    float n = noise3d(frag_position * 1000.0);

    // higher contrast
    n = smoothstep(0.25, 0.75, n);

    // output is yellow + gradients
    gl_FragColor = vec4(1.0, 0.3 + n * 0.7, 0.05, 1.0);
}
