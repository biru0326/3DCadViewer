#version 330 core

layout(location = 0) in vec3 aPosition;

uniform mat4 uMvp;
uniform mat4 uModel;

out vec3 vWorldPosition;

void main()
{
    vec4 worldPosition = uModel * vec4(aPosition, 1.0);
    vWorldPosition = worldPosition.xyz;
    gl_Position = uMvp * vec4(aPosition, 1.0);
}
