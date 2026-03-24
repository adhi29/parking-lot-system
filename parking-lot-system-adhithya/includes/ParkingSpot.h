#ifndef PARKINGSPOT_H
#define PARKINGSPOT_H
#include <string>
#include <ctime>
#include "Vehicle.h"
using namespace std;
string getRealTime();
class ParkingSpot
{
private:
    int levelNumber;         
    int spotNumber;          
    VehicleType allowedType; 
    Vehicle *parkedVehicle;  
    time_t entryTime;        
    string entryTimeStr;     
public:
    ParkingSpot(int lvl, int num, VehicleType type);
    bool isAvailable();
    bool canFitVehicle(Vehicle *v);
    bool parkVehicle(Vehicle *v);
    Vehicle *removeVehicle(int &hoursOut);
    string getParkedVehicleInfo();
    string getPlate();
    string getPosition();
};
#endif