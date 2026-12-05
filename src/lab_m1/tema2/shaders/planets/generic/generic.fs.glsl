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

float random1d(float value) {
    return fract(sin(value) * 43758.5453);
}

float noise1d(float value) {
    float i = floor(value);
    float f = fract(value);
    return mix(random1d(i), random1d(i + 1.0), smoothstep(0.0, 1.0, f));
}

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
    // Extract the planet's uniform scale (radius) from the Model matrix
    float planetSeed = length(Model[0].xyz) * 37.0;

    // Derive a unique offset and frequency k in [2.5, 6.5] for this planet
    vec3 off = vec3(
        random1d(planetSeed) * 100,
        random1d(planetSeed + 1) * 100,
        random1d(planetSeed + 2) * 100
    );
    float k = 2.5 + random1d(planetSeed + 3) * 4.0;

    // Evaluate noise in local space (frag_position) so regions stick to the surface
    float n = noise3d(k * frag_position + off);

    float seaLevel = 0.52;
    vec3 color1 = vec3(
        random1d(planetSeed + 4.0) * 0.5,
        random1d(planetSeed + 5.0) * 0.5,
        random1d(planetSeed + 6.0) * 0.5
    );

    vec3 color2 = vec3(
        0.5 + random1d(planetSeed + 7.0) * 0.5,
        0.5 + random1d(planetSeed + 8.0) * 0.5,
        0.5 + random1d(planetSeed + 9.0) * 0.5
    );

    vec3 color = mix(color1, color2, n);

    gl_FragColor = vec4(color, 1.0);
}
