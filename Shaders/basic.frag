#version 330 core
in vec2 vUV;
out vec4 FragColor;

uniform vec4 uColor;          // boja ili tint (mnozi se sa teksturom)
uniform sampler2D uTexture;
uniform bool uUseTexture;

void main()
{
    if (uUseTexture)
        FragColor = texture(uTexture, vUV) * uColor;
    else
        FragColor = uColor;
}