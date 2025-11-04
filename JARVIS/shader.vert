#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 MVP; // model-view-projection matrix

void main() {
    gl_Position = MVP * vec4(aPos, 1.0);
    gl_PointSize = 3.0; // size of each vertex point
}

/*
#version 330 core
layout(location = 0) in vec2 aPos;
out vec2 vUV;

void main()
{
    vUV = aPos * 0.5 + 0.5; // map [-1,1] -> [0,1]
    gl_Position = vec4(aPos, 0.0, 1.0);
}
*/