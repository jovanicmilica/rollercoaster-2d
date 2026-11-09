#version 330 core
out vec4 FragColor;

uniform vec4 uColor;  // RGBA, alfa omogucava providnost

void main()
{
    FragColor = uColor;
}