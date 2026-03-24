#include <iostream>
#include "Level.h"
using namespace std;
Level::Level(int num, int count, VehicleType t, int rate)
{
    levelNumber = num;
    ratePerHour = rate;
    for (int i = 0; i < count; i++)
    {
        spots.push_back(ParkingSpot(levelNumber, i + 1, t));
    }
}
bool Level::hasPlate(string plate)
{
    for (int i = 0; i < spots.size(); i++)
    {
        if (spots[i].getPlate() == plate)
            return true;
    }
    return false;
}
bool Level::parkVehicle(Vehicle *v)
{
    for (int i = 0; i < spots.size(); i++)
    {
        if (spots[i].isAvailable() && spots[i].canFitVehicle(v))
        {
            if (spots[i].parkVehicle(v))
            {
                cout << "  Parked at    : " << spots[i].getPosition() << endl;
                return true; 
            }
        }
    }
    return false; 
}
Vehicle *Level::unparkVehicle(string plate)
{
    for (int i = 0; i < spots.size(); i++)
    {
        if (spots[i].isAvailable() == false && spots[i].getPlate() == plate)
        {
            int hours = 0;
            Vehicle *v = spots[i].removeVehicle(hours);
            int cost = hours * ratePerHour;
            cout << "  Exited from  : " << spots[i].getPosition() << endl;
            cout << "  Total Cost   : Rs." << cost << endl;
            return v;
        }
    }
    return nullptr; 
}
void Level::showAvailability()
{
    int freeSpots = 0;
    for (int i = 0; i < spots.size(); i++)
    {
        if (spots[i].isAvailable())
            freeSpots++;
    }
    cout << "  Level " << levelNumber << " : "
         << freeSpots << "/" << spots.size() << " spots free" << endl;
}
void Level::showParkedVehicles()
{
    bool anyParked = false;
    for (int i = 0; i < spots.size(); i++)
    {
        string info = spots[i].getParkedVehicleInfo();

        if (info != "")
        {
            cout << info;
            anyParked = true;
        }
    }
    if (anyParked == false)
        cout << "  No vehicles parked on Level " << levelNumber << endl;
}