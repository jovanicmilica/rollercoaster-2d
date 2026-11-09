#include <cmath>
#include "../Header/Vehicle.h"
#include "../Header/Renderer.h"
#include "../Header/Track.h"

static const float SEAT_W = 32.0f;
static const float PAD = 6.0f;
static const float BODY_W = SEAT_COUNT * SEAT_W + 2.0f * PAD;
static const float PASSENGER_SIZE = 28.0f;
static const float SEAT_Y = 20.0f;   // visina sjedista iznad pruge (lokalno)
static const float SEAT_H = 32.0f;   // visina sjedista

static Vehicle vehicle;
static unsigned int passengerTex, beltTex;

// Lokalne koordinate vozila (x napred, y gore) -> koordinate ekrana
static void toWorld(float lx, float ly, float& wx, float& wy)
{
    float c = cosf(vehicle.angle);
    float s = sinf(vehicle.angle);
    wx = vehicle.x + lx * c - ly * s;
    wy = vehicle.y + lx * s + ly * c;
}

// Sjediste 0 je prednje (krajnje desno), pa kolonu brojimo od pozadi
static float seatLocalX(int seat)
{
    return PAD + (SEAT_COUNT - 1 - seat) * SEAT_W;
}

static void drawLocalRect(float lx, float ly, float w, float h, float r, float g, float b, float a)
{
    float wx, wy;
    toWorld(lx, ly, wx, wy);
    drawRectRotated(wx, wy, w, h, vehicle.angle, r, g, b, a);
}

static void drawLocalTexture(float lx, float ly, float w, float h, unsigned int tex)
{
    float wx, wy;
    toWorld(lx, ly, wx, wy);
    drawTexturedRectRotated(wx, wy, w, h, vehicle.angle, tex, 1.0f, 1.0f, 1.0f, 1.0f);
}

void initVehicle(unsigned int passengerTexture, unsigned int beltTexture)
{
    passengerTex = passengerTexture;
    beltTex = beltTexture;

    // Pocetak pruge; +4 jer je pruga debela 8 piksela
    const Vec2& start = getTrackPoints()[0];
    vehicle.x = start.x + 5.0f;
    vehicle.y = start.y + 4.0f;
    vehicle.angle = 0.0f;
}

void addPassenger()
{
    for (int i = 0; i < SEAT_COUNT; i++)
    {
        if (!vehicle.seats[i].occupied)
        {
            vehicle.seats[i].occupied = true;
            return;
        }
    }
}

bool buckleAt(float mouseX, float mouseY)
{
    // Test je bez rotacije jer je vozilo pri ukrcavanju na ravnom dijelu (ugao 0)
    for (int i = 0; i < SEAT_COUNT; i++)
    {
        if (!vehicle.seats[i].occupied) continue;

        float left = vehicle.x + seatLocalX(i) + 2.0f;
        float bottom = vehicle.y + SEAT_Y + 2.0f;

        if (mouseX >= left && mouseX <= left + PASSENGER_SIZE &&
            mouseY >= bottom && mouseY <= bottom + PASSENGER_SIZE)
        {
            vehicle.seats[i].buckled = true;
            return true;
        }
    }
    return false;
}

void drawVehicle()
{
    // Karoserija i tockovi
    drawLocalRect(0.0f, 6.0f, BODY_W, 14.0f, 0.2f, 0.25f, 0.5f, 1.0f);
    drawLocalRect(18.0f, 0.0f, 18.0f, 12.0f, 0.1f, 0.1f, 0.1f, 1.0f);
    drawLocalRect(BODY_W - 36.0f, 0.0f, 18.0f, 12.0f, 0.1f, 0.1f, 0.1f, 1.0f);

    for (int i = 0; i < SEAT_COUNT; i++)
    {
        float sx = seatLocalX(i);

        // Sjediste (tamna poluprovidna pozadina, vidljivo i kad je prazno)
        drawLocalRect(sx + 1.0f, SEAT_Y, SEAT_W - 2.0f, SEAT_H, 0.1f, 0.1f, 0.15f, 0.6f);

        if (vehicle.seats[i].occupied)
        {
            drawLocalTexture(sx + 2.0f, SEAT_Y + 2.0f, PASSENGER_SIZE, PASSENGER_SIZE, passengerTex);

            if (vehicle.seats[i].buckled)
                drawLocalTexture(sx + 2.0f, SEAT_Y + 2.0f, PASSENGER_SIZE, PASSENGER_SIZE, beltTex);
        }
    }
}