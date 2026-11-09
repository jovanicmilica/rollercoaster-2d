#pragma once

void initRenderer(int screenW, int screenH);
void drawRect(float x, float y, float w, float h, float r, float g, float b, float a);
void drawRectRotated(float x, float y, float w, float h, float angle, float r, float g, float b, float a);
void drawLine(float x1, float y1, float x2, float y2, float thickness, float r, float g, float b, float a);
void drawTexturedRect(float x, float y, float w, float h, unsigned int texture,
    float r, float g, float b, float a);
void drawTexturedRectRotated(float x, float y, float w, float h, float angle, unsigned int texture,
    float r, float g, float b, float a);
void destroyRenderer();