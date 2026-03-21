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
uniform int   uSelected;    // 1 = selection highlight
uniform float uTime;        // elapsed seconds (for animation)

out vec4 FragColor;

void main() {
    vec3 norm     = normalize(vNorm);
    vec3 lightDir = normalize(uLightPos - vFragPos);
    vec3 viewDir  = normalize(uViewPos  - vFragPos);
    vec3 halfDir  = normalize(lightDir + viewDir);

    float diff = max(dot(norm, lightDir), 0.0);
    float spec = pow(max(dot(norm, halfDir), 0.0), uShininess);

    // Second fill light (cool blue from opposite direction)
    vec3 fillDir = normalize(-uLightPos + vec3(-5.0, 3.0, -5.0));
    float fill   = max(dot(norm, fillDir), 0.0) * 0.18;

    vec3 base    = uBaseColor.rgb * vVertColor;
    vec3 ambient = uAmbient * base;
    vec3 diffuse = diff  * base + fill * base;
    vec3 specular= spec  * vec3(0.9, 0.9, 1.0);  // slightly cool specular

    // Rim / Fresnel highlight (brightens silhouette edges)
    float rimFactor = 1.0 - max(dot(viewDir, norm), 0.0);
    rimFactor = pow(rimFactor, 3.5);
    vec3 rim = rimFactor * base * 0.45;

    vec3 color = ambient + diffuse + specular + rim;

    // Selection glow: animated pulsing halo
    if (uSelected == 1) {
        float pulse = 0.55 + 0.45 * sin(uTime * 5.0);
        color += vec3(0.70, 0.60, 0.02) * pulse * 0.75;
        // Extra specular ring on selected piece
        color += rimFactor * vec3(0.8, 0.7, 0.1) * pulse * 0.5;
    }

    FragColor = vec4(color, uBaseColor.a);
}
