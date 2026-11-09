#version 330 core
layout(location = 0) in vec2 aPos;   // tjeme jedinicnog kvadrata (0..1)

uniform vec2 uResolution;  // dimenzije ekrana u pikselima
uniform vec2 uPos;         // donji lijevi ugao pravougaonika u pikselima
uniform vec2 uSize;        // sirina i visina u pikselima

void main()
{
    vec2 pixel = uPos + aPos * uSize;               // pozicija tjemena u pikselima
    vec2 ndc = pixel / uResolution * 2.0 - 1.0;     // piksel -> NDC (-1..1)
    gl_Position = vec4(ndc, 0.0, 1.0);
}