#version 450 core

layout(location = 0) in vec2 aPos;
layout(location = 1) in vec3 aColor;

layout(std140, binding = 0) uniform CameraBlock {
    mat4 u_ViewProj;
};

layout(std140, binding = 1) uniform ObjectBlock {
    mat4 u_Model;
};

out vec3 vColor;

void main() {
    vColor = aColor;
    gl_Position = u_ViewProj * u_Model * vec4(aPos, 0.0, 1.0);
}
