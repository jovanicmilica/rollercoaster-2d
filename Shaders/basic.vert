#version 330 core
layout(location = 0) in vec2 aPos;

uniform vec2 uResolution;
uniform vec2 uPos;     // donji lijevi ugao (oko njega se rotira)
uniform vec2 uSize;
uniform float uAngle;  // ugao rotacije u radijanima

out vec2 vUV;

void main()
{
    vUV = aPos;
    vec2 local = aPos * uSize;              // tjeme u odnosu na ugao pravougaonika
    float c = cos(uAngle);
    float s = sin(uAngle);
    vec2 rotated = vec2(local.x * c - local.y * s,
                        local.x * s + local.y * c);  // rotacija oko donjeg lijevog ugla
    vec2 pixel = uPos + rotated;
    vec2 ndc = pixel / uResolution * 2.0 - 1.0;
    gl_Position = vec4(ndc, 0.0, 1.0);
}