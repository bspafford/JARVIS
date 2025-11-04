#version 330 core

in vec3 FragPosWorld;

out vec4 FragColor;

uniform vec3 color1;
uniform vec3 color2;

void main() {
    vec3 color = mix(color1, color2, 4.f * length(FragPosWorld) - 4.f);
    FragColor = vec4(color, 1.0);
}