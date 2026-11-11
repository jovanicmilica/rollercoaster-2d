#pragma once

void initVehicle(unsigned int passengerTexture, unsigned int beltTexture);
void addPassenger();                           
bool handleClick(float mouseX, float mouseY);   
bool startRide();                               
void signalSick(int seat);                      
void updateVehicle(float dt);
void drawVehicle();
void drawDigit(const struct CarFrame& car, int digit, float lx, float ly);   