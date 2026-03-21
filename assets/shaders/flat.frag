#version 330 core

in vec2 vUV;

uniform vec4  uColor;
uniform float uTime;   // for pulsing highlights
uniform int   uPulse;  // 1 = animate alpha

out vec4 FragColor;

void main() {
    vec4 c = uColor;
    if (uPulse == 1) {
        float alpha = 0.45 + 0.40 * sin(uTime * 5.5);
        c.a *= alpha;
    }
    FragColor = c;
}
