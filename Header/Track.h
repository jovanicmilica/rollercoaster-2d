#pragma once
#include <vector>

struct Vec2 { float x, y; };

void buildTrack(int screenW, int screenH);
void drawTrack();
const std::vector<Vec2>& getTrackPoints();

float getTrackLength();            
Vec2 getTrackPointAt(float s);     