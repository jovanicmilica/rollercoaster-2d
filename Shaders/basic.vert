#version 330 core
layout(location = 0) in vec2 aPos;

uniform vec2 uResolution;
uniform vec2 uPos;
uniform vec2 uSize;

out vec2 vUV;   // koordinata teksture, prosljedjuje se fragment sejderu

void main()
{
    vUV = aPos;  // kvadrat je 0..1, pa je UV isti kao pozicija
    vec2 pixel = uPos + aPos * uSize;
    vec2 ndc = pixel / uResolution * 2.0 - 1.0;
    gl_Position = vec4(ndc, 0.0, 1.0);
}