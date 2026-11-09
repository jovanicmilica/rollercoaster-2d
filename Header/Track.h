#pragma once
#include <vector>

struct Vec2 { float x, y; };

void buildTrack(int screenW, int screenH);
void drawTrack();
const std::vector<Vec2>& getTrackPoints();

float getTrackLength();            // ukupna duzina pruge u pikselima
Vec2 getTrackPointAt(float s);     // tacka na pruzi na udaljenosti s od pocetka