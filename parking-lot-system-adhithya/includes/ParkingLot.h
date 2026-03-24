#ifndef PARKINGLOT_H
#define PARKINGLOT_H
#include <vector>
#include "Level.h"
using namespace std;
class ParkingLot
{
private:
    static ParkingLot *instance; 
    vector<Level> levels;        
    ParkingLot();            
public:
    static ParkingLot *getInstance();
    static void destroy();
    void addLevel(Level level);
    void parkVehicle(Vehicle *v);
    Vehicle *unparkVehicle(string plate);
    void showAvailability();
    void trackVehicles();
};
#endif