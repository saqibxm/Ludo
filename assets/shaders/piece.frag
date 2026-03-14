#version 330 core

in vec3 vNorm;
in vec3 vFragPos;
in vec2 vUV;
in vec3 vVertColor;

uniform vec4  uBaseColor;
uniform vec3  uLightPos;
uniform vec3  uViewPos;
uniform float uShininess;
uniform float uAmbient;
uniform int   uSelected;

out vec4 FragColor;

void main() {
    vec3 norm     = normalize(vNorm);
    vec3 lightDir = normalize(uLightPos - vFragPos);
    vec3 viewDir  = normalize(uViewPos  - vFragPos);
    vec3 halfDir  = normalize(lightDir + viewDir);

    float diff = max(dot(norm, lightDir), 0.0);
    float spec = pow(max(dot(norm, halfDir), 0.0), uShininess);

    vec3 base     = uBaseColor.rgb * vVertColor;
    vec3 ambient  = uAmbient * base;
    vec3 diffuse  = diff * base;
    vec3 specular = spec * vec3(1.0);

    vec3 color = ambient + diffuse + specular;

    if (uSelected == 1) {
        float pulse = 0.5 + 0.5 * sin(gl_FragCoord.x * 0.4 + gl_FragCoord.y * 0.4);
        color += vec3(0.45, 0.40, 0.05) * pulse;
    }

    FragColor = vec4(color, uBaseColor.a);
}
