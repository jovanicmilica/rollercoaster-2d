#include <cmath>
#include <algorithm>
#include "../Header/Track.h"
#include "../Header/Renderer.h"

static std::vector<Vec2> trackPoints;
static std::vector<float> trackDist;   // trackDist[i] = duzina pruge od pocetka do tacke i

struct Hill
{
    float center;  // gdje je vrh (0..1 duz pruge)
    float height;  // visina vrha (udio visine ekrana)
    float width;   // sirina brijega (udio duzine pruge)
};

void buildTrack(int screenW, int screenH)
{
    trackPoints.clear();
    trackDist.clear();

    const int N = 600;                       // broj segmenata
    float xStart = screenW * 0.03f;
    float xEnd = screenW * 0.97f;
    float baseY = screenH * 0.12f;           // visina ravnog dijela

    // Tri brijega razlicitih visina i sirina; ravni dio na pocetku je za ukrcavanje
    Hill hills[] = {
        { 0.40f, 0.38f, 0.080f },
        { 0.62f, 0.55f, 0.075f },
        { 0.85f, 0.42f, 0.070f }
    };

    for (int i = 0; i <= N; i++)
    {
        float t = (float)i / N;              // t ide od 0 do 1 duz pruge

        float h = 0.0f;
        for (const Hill& hill : hills)
        {
            float d = (t - hill.center) / hill.width;
            h += hill.height * screenH * expf(-d * d);   // brijeg oblika exp(-d^2)
        }

        trackPoints.push_back({ xStart + t * (xEnd - xStart), baseY + h });
    }

    // Kumulativna duzina: trackDist[i] je put od pocetka pruge do tacke i
    trackDist.push_back(0.0f);
    for (size_t i = 1; i < trackPoints.size(); i++)
    {
        float dx = trackPoints[i].x - trackPoints[i - 1].x;
        float dy = trackPoints[i].y - trackPoints[i - 1].y;
        trackDist.push_back(trackDist.back() + sqrtf(dx * dx + dy * dy));
    }
}

void drawTrack()
{
    // Nosaci: tanak vertikalni pravougaonik od tla do pruge, na svakoj 10. tacki
    for (size_t i = 0; i < trackPoints.size(); i += 10)
        drawRect(trackPoints[i].x - 3.0f, 0.0f, 6.0f, trackPoints[i].y, 0.35f, 0.35f, 0.4f, 1.0f);

    // Pruga: duz izmedju svake dvije susjedne tacke
    for (size_t i = 0; i + 1 < trackPoints.size(); i++)
        drawLine(trackPoints[i].x, trackPoints[i].y,
            trackPoints[i + 1].x, trackPoints[i + 1].y,
            8.0f, 0.8f, 0.1f, 0.1f, 1.0f);
}

const std::vector<Vec2>& getTrackPoints()
{
    return trackPoints;
}

float getTrackLength()
{
    return trackDist.back();
}

Vec2 getTrackPointAt(float s)
{
    if (s <= 0.0f) return trackPoints.front();
    if (s >= trackDist.back()) return trackPoints.back();

    // Prva tacka ciji je put veci od s; trazena tacka je izmedju nje i prethodne
    size_t i = std::upper_bound(trackDist.begin(), trackDist.end(), s) - trackDist.begin();
    float segLen = trackDist[i] - trackDist[i - 1];
    float t = (s - trackDist[i - 1]) / segLen;

    const Vec2& a = trackPoints[i - 1];
    const Vec2& b = trackPoints[i];
    return { a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t };
}