#version 330 core

layout (location = 0) in vec3 aPos;

out vec3 FragPosWorld;

uniform mat4 model;
uniform mat4 MVP;

void main() {
    vec4 worldPos =  model * vec4(aPos, 1.0);
    FragPosWorld = worldPos.xyz;

    gl_Position = MVP * vec4(aPos, 1.0);
    gl_PointSize = 3.0;
}