#version 330 core

in vec3 vWorldPosition;

uniform vec3 uColor;
uniform vec3 uCamera;

out vec4 fragColor;

void main()
{
    vec3 normal = normalize(cross(dFdx(vWorldPosition), dFdy(vWorldPosition)));
    vec3 viewDirection = normalize(uCamera - vWorldPosition);
    if (dot(normal, viewDirection) < 0.0)
        normal = -normal;

    vec3 keyDirection = normalize(vec3(-0.45, 0.82, 0.38));
    vec3 fillDirection = normalize(vec3(0.55, 0.25, -0.50));
    float keyLight = max(dot(normal, keyDirection), 0.0);
    float fillLight = max(dot(normal, fillDirection), 0.0);
    vec3 diffuse = uColor * (0.30 + 0.52 * keyLight + 0.18 * fillLight);
    float specular = pow(max(dot(reflect(-keyDirection, normal), viewDirection), 0.0), 28.0) * 0.12;

    fragColor = vec4(diffuse + vec3(specular), 1.0);
}
