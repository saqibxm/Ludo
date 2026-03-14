#version 330 core

in vec2 vUV;
in vec3 vFragPos;
in vec3 vNorm;

uniform sampler2D uTexture;
uniform vec3  uLightPos;
uniform float uAmbient;

out vec4 FragColor;

void main() {
    vec4 texColor = texture(uTexture, vUV);
    vec3 norm     = normalize(vNorm);
    vec3 lightDir = normalize(uLightPos - vFragPos);
    float diff    = max(dot(norm, lightDir), 0.0);
    vec3 lit      = texColor.rgb * (uAmbient + diff * (1.0 - uAmbient));
    FragColor     = vec4(lit, texColor.a);
}
