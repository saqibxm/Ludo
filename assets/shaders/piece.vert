#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNorm;
layout(location = 2) in vec2 aUV;
layout(location = 3) in vec3 aColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMat;

out vec3 vNorm;
out vec3 vFragPos;
out vec2 vUV;
out vec3 vVertColor;

void main() {
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vFragPos   = worldPos.xyz;
    vNorm      = normalize(uNormalMat * aNorm);
    vUV        = aUV;
    vVertColor = aColor;
    gl_Position = uProjection * uView * worldPos;
}
