#version 330 core

layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aTex;

uniform float uX;
uniform float uY;
uniform vec2 uS;
out vec2 TexCoord;

void main() {
    vec2 scaledPos = aPos * uS;
    gl_Position = vec4(scaledPos.x + uX, scaledPos.y + uY, 0.0, 1.0);
    TexCoord = aTex;
}
