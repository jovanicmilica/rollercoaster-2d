#include <GL/glew.h>
#include "../Header/Renderer.h"
#include "../Header/Util.h"

static unsigned int rectShader, rectVAO, rectVBO;

void initRenderer(int screenW, int screenH)
{
    rectShader = createShader("Shaders/basic.vert", "Shaders/basic.frag");

	// Jedinicni kvadrat (0,0) do (1,1) koji ce se skalirati i translirati u fragment shaderu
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

    // Rezolucija se ne mijenja tokom rada, pa je postavljamo jednom
    glUseProgram(rectShader);
    glUniform2f(glGetUniformLocation(rectShader, "uResolution"), (float)screenW, (float)screenH);
}

void drawRect(float x, float y, float w, float h, float r, float g, float b, float a)
{
    glUseProgram(rectShader);
    glUniform2f(glGetUniformLocation(rectShader, "uPos"), x, y);
    glUniform2f(glGetUniformLocation(rectShader, "uSize"), w, h);
    glUniform4f(glGetUniformLocation(rectShader, "uColor"), r, g, b, a);

    glUniform1i(glGetUniformLocation(rectShader, "uUseTexture"), 0);
    glBindVertexArray(rectVAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}

void drawTexturedRect(float x, float y, float w, float h, unsigned int texture,
    float r, float g, float b, float a)
{
    glUseProgram(rectShader);
    glUniform2f(glGetUniformLocation(rectShader, "uPos"), x, y);
    glUniform2f(glGetUniformLocation(rectShader, "uSize"), w, h);
    glUniform4f(glGetUniformLocation(rectShader, "uColor"), r, g, b, a);
    glUniform1i(glGetUniformLocation(rectShader, "uUseTexture"), 1);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glUniform1i(glGetUniformLocation(rectShader, "uTexture"), 0);

    glBindVertexArray(rectVAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}

void destroyRenderer()
{
    glDeleteBuffers(1, &rectVBO);
    glDeleteVertexArrays(1, &rectVAO);
    glDeleteProgram(rectShader);
}