#pragma once

void initVehicle(unsigned int passengerTexture, unsigned int beltTexture);
void addPassenger();                         // popunjava prvo slobodno sjediste od napred
bool buckleAt(float mouseX, float mouseY);   // veze putnika ispod misa
bool startRide();                            // Enter: kreni ako su svi putnici vezani
void updateVehicle(float dt);
void drawVehicle();