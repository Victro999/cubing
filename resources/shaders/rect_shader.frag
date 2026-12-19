#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform vec4 uRect; // x, y, width, height
uniform float uTime;

out vec4 finalColor;

void main() {
    // Simple animated color gradient using fragColor and uTime
    vec3 color = 0.5 + 0.5 * cos(uTime + vec3(0.0, 2.0, 4.0));
    finalColor = vec4(color, 1.0) * fragColor;
}
