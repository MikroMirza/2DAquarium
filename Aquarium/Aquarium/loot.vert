#version 330 core

layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;

uniform float uX;
uniform float uY;
uniform vec2 uS;

uniform float uTilt;

out vec2 vUV;

void main()
{
    vec2 p = aPos * uS;

    float cs = cos(uTilt);
    float sn = sin(uTilt);
    p = vec2(
        p.x * cs - p.y * sn,
        p.x * sn + p.y * cs
    );

    p += vec2(uX, uY);

    gl_Position = vec4(p, 0.0, 1.0);
    vUV = aUV;
}
