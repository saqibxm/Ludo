#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNorm;
layout(location = 2) in vec2 aUV;
layout(location = 3) in vec3 aColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMat;

out vec2 vUV;
out vec3 vFragPos;
out vec3 vNorm;

void main() {
    vec4 wp  = uModel * vec4(aPos, 1.0);
    vFragPos = wp.xyz;
    vUV      = aUV;
    vNorm    = normalize(uNormalMat * aNorm);
    gl_Position = uProjection * uView * wp;
}
