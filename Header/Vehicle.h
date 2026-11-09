#pragma once

void initVehicle(unsigned int passengerTexture, unsigned int beltTexture);
void addPassenger();                            // Space: popunjava prvo slobodno sjediste od napred
bool handleClick(float mouseX, float mouseY);   // LOADING: veze putnika, UNLOADING: uklanja putnika
bool startRide();                               // Enter: kreni ako su svi putnici vezani
void signalSick(int seat);                      // tasteri 1-8: seat je 0..7, 0 je prednje sjediste
void updateVehicle(float dt);
void drawVehicle();
void drawDigit(const struct CarFrame& car, int digit, float lx, float ly);   // crtanje cifre u lokalnim koordinatama kolica