#include <GL/glew.h>
#include <cmath>
#include "../Header/Renderer.h"
#include "../Header/Util.h"

static unsigned int rectShader, rectVAO, rectVBO;
static int locPos, locSize, locAngle, locColor, locUseTex, locTexture;

void initRenderer(int screenW, int screenH)
{
    rectShader = createShader("Shaders/basic.vert", "Shaders/basic.frag");

    // Jedinicni kvadrat; velicina, pozicija i ugao dolaze iz uniformi
    float verts[] = {
        0.0f, 0.0f,
        1.0f, 0.0f,
        1.0f, 1.0f,
        0.0f, 1.0f
    };

    glGenVertexArrays(1, &rectVAO);
    glGenBuffers(1, &rectVBO);

    glBindVertexArray(rectVAO);
    glBindBuffer(GL_ARRAY_BUFFER, rectVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Lokacije uniformi trazimo jednom, ne u svakom crtanju
    locPos = glGetUniformLocation(rectShader, "uPos");
    locSize = glGetUniformLocation(rectShader, "uSize");
    locAngle = glGetUniformLocation(rectShader, "uAngle");
    locColor = glGetUniformLocation(rectShader, "uColor");
    locUseTex = glGetUniformLocation(rectShader, "uUseTexture");
    locTexture = glGetUniformLocation(rectShader, "uTexture");

    glUseProgram(rectShader);
    glUniform2f(glGetUniformLocation(rectShader, "uResolution"), (float)screenW, (float)screenH);
}

// ovu funkciju pozivaju sve ostale funkcije za crtanje
static void submit(float x, float y, float w, float h, float angle,
    unsigned int texture, bool useTexture,
    float r, float g, float b, float a)
{
    glUseProgram(rectShader);
    glUniform2f(locPos, x, y);
    glUniform2f(locSize, w, h);
    glUniform1f(locAngle, angle);
    glUniform4f(locColor, r, g, b, a);
    glUniform1i(locUseTex, useTexture ? 1 : 0);

    if (useTexture)
    {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);
        glUniform1i(locTexture, 0);
    }

    glBindVertexArray(rectVAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}

// obican pravougaonik bez rotacije
void drawRect(float x, float y, float w, float h, float r, float g, float b, float a)
{
    submit(x, y, w, h, 0.0f, 0, false, r, g, b, a);
}

// crtanje pravougaonika rotiranog oko donjeg lijevog ugla
void drawRectRotated(float x, float y, float w, float h, float angle, float r, float g, float b, float a)
{
    submit(x, y, w, h, angle, 0, false, r, g, b, a);
}

// crta liniju (rotiran pravougaonik) i sama racuna ugao i duzinu izmedju tacaka
void drawLine(float x1, float y1, float x2, float y2, float thickness, float r, float g, float b, float a)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float length = sqrtf(dx * dx + dy * dy);
    float angle = atan2f(dy, dx);

    // Pravougaonik se rotira oko donjeg lijevog ugla, pa pocetak pomjerimo
    // za pola debljine okomito na duz da linija bude centrirana na tacke
    float startX = x1 + sinf(angle) * thickness * 0.5f;
    float startY = y1 - cosf(angle) * thickness * 0.5f;

	// dodajemo 1 px preklapanja da ne bi ostajale male praznine izmedju linija
    submit(startX, startY, length + 1.0f, thickness, angle, 0, false, r, g, b, a);
}

// crtanje teksturisanog pravougaonika
void drawTexturedRect(float x, float y, float w, float h, unsigned int texture,
    float r, float g, float b, float a)
{
    submit(x, y, w, h, 0.0f, texture, true, r, g, b, a);
}

void drawTexturedRectRotated(float x, float y, float w, float h, float angle, unsigned int texture,
    float r, float g, float b, float a)
{
    submit(x, y, w, h, angle, texture, true, r, g, b, a);
}

void destroyRenderer()
{
    glDeleteBuffers(1, &rectVBO);
    glDeleteVertexArrays(1, &rectVAO);
    glDeleteProgram(rectShader);
}