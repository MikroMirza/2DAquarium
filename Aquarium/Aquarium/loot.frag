#version 330 core

in vec2 vUV;
out vec4 FragColor;

uniform sampler2D uTexture;

void main()
{
    vec4 tex = texture(uTexture, vUV);

    if (tex.a < 0.05)
        discard;

    FragColor = tex;
}
