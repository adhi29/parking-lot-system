#include <iostream>
#include "ParkingLot.h"
using namespace std;
ParkingLot *ParkingLot::instance = nullptr;
ParkingLot::ParkingLot() {}
ParkingLot *ParkingLot::getInstance()
{
    if (instance == nullptr)
        instance = new ParkingLot();
    return instance;
}
void ParkingLot::destroy()
{
    delete instance;
    instance = nullptr;
}
void ParkingLot::addLevel(Level level)
{
    levels.push_back(level);
}
void ParkingLot::parkVehicle(Vehicle *v)
{
    for (int i = 0; i < levels.size(); i++)
    {
        if (levels[i].hasPlate(v->getPlate()))
        {
            cout << "  This vehicle is already parked!" << endl;
            return;
        }
    }
    for (int i = 0; i < levels.size(); i++)
    {
        if (levels[i].parkVehicle(v))
            return; 
    }
    cout << " Sorry, parking is full!" << endl;
}
Vehicle *ParkingLot::unparkVehicle(string plate)
{
    for (int i = 0; i < levels.size(); i++)
    {
        Vehicle *v = levels[i].unparkVehicle(plate);
        if (v != nullptr)
            return v; 
    }
    cout << " Vehicle not found!" << endl;
    return nullptr;
}
void ParkingLot::showAvailability()
{
    cout << "\n Availability " << endl;
    for (int i = 0; i < levels.size(); i++)
    {
        levels[i].showAvailability();
    }
}
void ParkingLot::trackVehicles()
{
    cout << "\n  Parked Vehicles   " << endl;
    for (int i = 0; i < levels.size(); i++)
    {
        cout << "\n  Level " << i + 1 << " " << endl;
        levels[i].showParkedVehicles();
    }
}