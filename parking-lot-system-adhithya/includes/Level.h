#ifndef LEVEL_H
#define LEVEL_H
#include <vector>
#include "ParkingSpot.h"
using namespace std;
class Level
{
private:
    int levelNumber;           
    vector<ParkingSpot> spots; 
    int ratePerHour;           
public:
    Level(int num, int count, VehicleType t, int rate);
    bool hasPlate(string plate);
    bool parkVehicle(Vehicle *v);
     Vehicle *unparkVehicle(string plate);
     void showAvailability();
      void showParkedVehicles();
};
#endif