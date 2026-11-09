#pragma once

void initRenderer(int screenW, int screenH);
void drawRect(float x, float y, float w, float h, float r, float g, float b, float a);
void drawTexturedRect(float x, float y, float w, float h, unsigned int texture,
    float r, float g, float b, float a);
void destroyRenderer();
