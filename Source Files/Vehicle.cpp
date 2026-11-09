#include <cmath>
#include "../Header/Vehicle.h"
#include "../Header/Renderer.h"
#include "../Header/Track.h"

enum class RideState { LOADING, ACCELERATING, RIDING, BRAKING, STOPPED, RETURNING, UNLOADING };

struct Seat
{
    bool occupied = false;
    bool buckled = false;
    bool sick = false;
};

// Polozaj i ugao jednih kolica: (x, y) je tacka na pruzi ispod sredine kolica
struct CarFrame
{
    float x, y, angle;
};

static const int SEAT_COUNT = 8;
static const float SEAT_W = 32.0f;            // duzina jednih kolica
static const float SEAT_H = 32.0f;            // visina sjedista
static const float PASSENGER_SIZE = 28.0f;
static const float PASSENGER_Y = 20.0f;       // visina putnika iznad pruge (lokalno)
static const float TRAIN_LENGTH = SEAT_COUNT * SEAT_W;
static const float START_FRONT_S = TRAIN_LENGTH + 12.0f;   // polozaj prednjeg kraja na startu

static const float CRUISE_SPEED = 320.0f;     // zadata brzina (px/s)
static const float ACCELERATION = 300.0f;     // ubrzanje na startu (px/s^2)
static const float BRAKE_DECELERATION = 400.0f;   // usporenje kad nekom pozli (px/s^2)
static const float STOP_DURATION = 10.0f;     // koliko vozilo stoji poslije mucnine (s)
static const float RETURN_SPEED = 60.0f;      // spori povratak na pocetak (px/s)

static Seat seats[SEAT_COUNT];                // seats[0] je prednje sjediste
static RideState state = RideState::LOADING;
static float frontS = 0.0f;                   // put od pocetka pruge do prednjeg kraja vozila
static float speed = 0.0f;
static float stopTimer = 0.0f;
static unsigned int passengerTex, beltTex;

// Kolica i na prugu: sredina kolica je na putu frontS - (i + 0.5) * SEAT_W,
// a ugao je pravac izmedju tacaka pruge ispod zadnjeg i prednjeg kraja kolica
static CarFrame carFrame(int i)
{
    float sc = frontS - (i + 0.5f) * SEAT_W;
    Vec2 center = getTrackPointAt(sc);
    Vec2 rear = getTrackPointAt(sc - SEAT_W * 0.5f);
    Vec2 front = getTrackPointAt(sc + SEAT_W * 0.5f);
    return { center.x, center.y, atan2f(front.y - rear.y, front.x - rear.x) };
}

// Lokalne koordinate kolica (x napred, y gore) -> koordinate ekrana
static void toWorld(const CarFrame& f, float lx, float ly, float& wx, float& wy)
{
    float c = cosf(f.angle);
    float s = sinf(f.angle);
    wx = f.x + lx * c - ly * s;
    wy = f.y + lx * s + ly * c;
}

static void drawLocalRect(const CarFrame& f, float lx, float ly, float w, float h,
    float r, float g, float b, float a)
{
    float wx, wy;
    toWorld(f, lx, ly, wx, wy);
    drawRectRotated(wx, wy, w, h, f.angle, r, g, b, a);
}

static void drawLocalTexture(const CarFrame& f, float lx, float ly, float w, float h,
    unsigned int tex, float r, float g, float b)
{
    float wx, wy;
    toWorld(f, lx, ly, wx, wy);
    drawTexturedRectRotated(wx, wy, w, h, f.angle, tex, r, g, b, 1.0f);
}

// Faktor brzine prema nagibu pruge ispod sredine vozila:
// ravno = 1, uzbrdica < 1, nizbrdica > 1
static float speedFactor()
{
    float sc = frontS - TRAIN_LENGTH * 0.5f;
    Vec2 a = getTrackPointAt(sc - 10.0f);
    Vec2 b = getTrackPointAt(sc + 10.0f);

    float len = sqrtf((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y));
    if (len < 0.001f) return 1.0f;

    float sinAngle = (b.y - a.y) / len;       // +1 uzbrdo, -1 nizbrdo
    float f = 1.0f - 0.9f * sinAngle;

    if (f < 0.3f) f = 0.3f;
    if (f > 2.0f) f = 2.0f;
    return f;
}

// Pomjera vozilo naprijed; na kraju pruge zapocinje povratak
static void advance(float dt)
{
    frontS += speed * dt;

    if (frontS >= getTrackLength())
    {
        frontS = getTrackLength();
        speed = 0.0f;
        state = RideState::RETURNING;
    }
}

static bool anyPassengers()
{
    for (int i = 0; i < SEAT_COUNT; i++)
        if (seats[i].occupied) return true;
    return false;
}

void initVehicle(unsigned int passengerTexture, unsigned int beltTexture)
{
    passengerTex = passengerTexture;
    beltTex = beltTexture;

    // Vozilo pocinje na ravnom dijelu pruge
    frontS = START_FRONT_S;
    speed = 0.0f;
    state = RideState::LOADING;
}

void addPassenger()
{
    if (state != RideState::LOADING) return;

    for (int i = 0; i < SEAT_COUNT; i++)
    {
        if (!seats[i].occupied)
        {
            seats[i].occupied = true;
            return;
        }
    }
}

bool handleClick(float mouseX, float mouseY)
{
    if (state != RideState::LOADING && state != RideState::UNLOADING) return false;

    for (int i = 0; i < SEAT_COUNT; i++)
    {
        if (!seats[i].occupied) continue;

        // Misa pretvaramo u lokalne koordinate kolica (obrnuta rotacija)
        CarFrame f = carFrame(i);
        float dx = mouseX - f.x;
        float dy = mouseY - f.y;
        float c = cosf(f.angle);
        float s = sinf(f.angle);
        float lx = dx * c + dy * s;
        float ly = -dx * s + dy * c;

        if (lx >= -PASSENGER_SIZE * 0.5f && lx <= PASSENGER_SIZE * 0.5f &&
            ly >= PASSENGER_Y && ly <= PASSENGER_Y + PASSENGER_SIZE)
        {
            if (state == RideState::LOADING)
            {
                seats[i].buckled = true;
            }
            else
            {
                // Pri iskrcavanju klik uklanja putnika; kad nestanu svi, moze nova tura
                seats[i] = Seat();
                if (!anyPassengers()) state = RideState::LOADING;
            }
            return true;
        }
    }
    return false;
}

bool startRide()
{
    if (state != RideState::LOADING) return false;

    for (int i = 0; i < SEAT_COUNT; i++)
        if (seats[i].occupied && !seats[i].buckled) return false;   // nevezan putnik: nista se ne desi

    if (!anyPassengers()) return false;        // nema putnika, nema voznje

    speed = 0.0f;
    state = RideState::ACCELERATING;
    return true;
}

void signalSick(int seat)
{
    if (seat < 0 || seat >= SEAT_COUNT || !seats[seat].occupied) return;

    bool riding = (state == RideState::ACCELERATING || state == RideState::RIDING);
    bool stopping = (state == RideState::BRAKING || state == RideState::STOPPED);
    if (!riding && !stopping) return;

    seats[seat].sick = true;
    if (riding) state = RideState::BRAKING;    // vec zaustavljeno vozilo samo oboji jos jednog putnika
}

void updateVehicle(float dt)
{
    switch (state)
    {
    case RideState::ACCELERATING:
        speed += ACCELERATION * dt;
        if (speed >= CRUISE_SPEED)
        {
            speed = CRUISE_SPEED;
            state = RideState::RIDING;
        }
        advance(dt);
        break;

    case RideState::RIDING:
        speed = CRUISE_SPEED * speedFactor();
        advance(dt);
        break;

    case RideState::BRAKING:
        speed -= BRAKE_DECELERATION * dt;
        if (speed <= 0.0f)
        {
            speed = 0.0f;
            stopTimer = STOP_DURATION;
            state = RideState::STOPPED;
        }
        advance(dt);
        break;

    case RideState::STOPPED:
        stopTimer -= dt;
        if (stopTimer <= 0.0f) state = RideState::RETURNING;
        break;

    case RideState::RETURNING:
        frontS -= RETURN_SPEED * dt;
        if (frontS <= START_FRONT_S)
        {
            frontS = START_FRONT_S;
            for (int i = 0; i < SEAT_COUNT; i++)
                seats[i].buckled = false;      // na pocetku se svi putnici sami odvezu
            state = RideState::UNLOADING;
        }
        break;

    default:    // LOADING i UNLOADING: vozilo miruje
        break;
    }
}

// Cifre 0-9 kao kombinacija 7 segmenata (bitovi: a=1, b=2, c=4, d=8, e=16, f=32, g=64)
//   aaa
//  f   b
//   ggg
//  e   c
//   ddd
static const unsigned char DIGIT_SEGMENTS[10] = { 0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F };

// (lx, ly) je donji lijevi ugao cifre u lokalnim koordinatama kolica
static void drawDigit(const CarFrame& car, int digit, float lx, float ly)
{
    const float W = 8.0f, H = 14.0f, T = 2.0f;   // sirina, visina, debljina segmenta
    unsigned char m = DIGIT_SEGMENTS[digit];

    if (m & 0x01) drawLocalRect(car, lx, ly + H - T, W, T, 1.0f, 1.0f, 1.0f, 1.0f);   // a
    if (m & 0x02) drawLocalRect(car, lx + W - T, ly + H / 2, T, H / 2, 1.0f, 1.0f, 1.0f, 1.0f);   // b
    if (m & 0x04) drawLocalRect(car, lx + W - T, ly, T, H / 2, 1.0f, 1.0f, 1.0f, 1.0f);   // c
    if (m & 0x08) drawLocalRect(car, lx, ly, W, T, 1.0f, 1.0f, 1.0f, 1.0f);   // d
    if (m & 0x10) drawLocalRect(car, lx, ly, T, H / 2, 1.0f, 1.0f, 1.0f, 1.0f);   // e
    if (m & 0x20) drawLocalRect(car, lx, ly + H / 2, T, H / 2, 1.0f, 1.0f, 1.0f, 1.0f);   // f
    if (m & 0x40) drawLocalRect(car, lx, ly + H / 2 - T / 2, W, T, 1.0f, 1.0f, 1.0f, 1.0f);   // g
}

void drawVehicle()
{
    float hw = SEAT_W * 0.5f;

    for (int i = 0; i < SEAT_COUNT; i++)
    {
        CarFrame f = carFrame(i);

        // Tockovi i karoserija (pruga je debela 8 px, pa je njen gornji rub na y = 4)
        drawLocalRect(f, -hw + 3.0f, 4.0f, 10.0f, 10.0f, 0.1f, 0.1f, 0.1f, 1.0f);
        drawLocalRect(f, hw - 13.0f, 4.0f, 10.0f, 10.0f, 0.1f, 0.1f, 0.1f, 1.0f);
        drawLocalRect(f, -hw, 10.0f, SEAT_W, 8.0f, 0.2f, 0.25f, 0.5f, 1.0f);

        // Sjediste (tamna poluprovidna pozadina, vidljivo i kad je prazno)
        drawLocalRect(f, -hw + 1.0f, 18.0f, SEAT_W - 2.0f, SEAT_H, 0.1f, 0.1f, 0.15f, 0.6f);

        drawDigit(f, i + 1, -4.0f, 53.0f);   // broj sjedista iznad putnika

        if (seats[i].occupied)
        {
            // Putnik kome je pozlilo se boji u zeleno (tint mnozi boju teksture)
            float r = seats[i].sick ? 0.4f : 1.0f;
            float g = 1.0f;
            float b = seats[i].sick ? 0.4f : 1.0f;
            drawLocalTexture(f, -PASSENGER_SIZE * 0.5f, PASSENGER_Y, PASSENGER_SIZE, PASSENGER_SIZE,
                passengerTex, r, g, b);

            if (seats[i].buckled)
                drawLocalTexture(f, -PASSENGER_SIZE * 0.5f, PASSENGER_Y, PASSENGER_SIZE, PASSENGER_SIZE,
                    beltTex, 1.0f, 1.0f, 1.0f);
        }
    }
}