#pragma once

const int SEAT_COUNT = 8;

struct Seat
{
    bool occupied = false;
    bool buckled = false;
};

struct Vehicle
{
    float x = 0.0f;       // zadnja donja tacka vozila na pruzi (pikseli)
    float y = 0.0f;
    float angle = 0.0f;   // rotacija vozila u radijanima
    Seat seats[SEAT_COUNT];   // seats[0] je prednje sjediste
};

void initVehicle(unsigned int passengerTexture, unsigned int beltTexture);
void addPassenger();                         // popunjava prvo slobodno sjediste od napred
bool buckleAt(float mouseX, float mouseY);   // veze putnika ispod misa, vraca true ako je neko vezan
void drawVehicle();