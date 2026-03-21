#version 330 core

in vec2 vUV;
in vec3 vFragPos;
in vec3 vNorm;

uniform sampler2D uTexture;
uniform vec3  uLightPos;
uniform vec3  uViewPos;
uniform float uAmbient;
uniform float uShininess;

out vec4 FragColor;

void main() {
    vec4  texColor = texture(uTexture, vUV);
    vec3  norm     = normalize(vNorm);
    vec3  lightDir = normalize(uLightPos - vFragPos);
    vec3  viewDir  = normalize(uViewPos  - vFragPos);
    vec3  halfDir  = normalize(lightDir + viewDir);

    float diff = max(dot(norm, lightDir), 0.0);
    float spec = pow(max(dot(norm, halfDir), 0.0), uShininess) * 0.35;

    // Soft fill light from opposite side
    float fill = max(dot(norm, -lightDir), 0.0) * 0.12;

    vec3 lit = texColor.rgb * (uAmbient + diff * (1.0 - uAmbient) + fill)
             + vec3(spec);

    FragColor = vec4(lit, texColor.a);
}
