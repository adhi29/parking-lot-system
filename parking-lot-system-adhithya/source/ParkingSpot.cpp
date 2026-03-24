#include <iostream>
#include <ctime>
#include <cmath>
#include "ParkingSpot.h"
using namespace std;
string getRealTime()
{
    time_t now = time(0);
    struct tm *localTime = localtime(&now);
    char buffer[50];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %I:%M:%S %p", localTime);
    return string(buffer);
}
ParkingSpot::ParkingSpot(int lvl, int num, VehicleType type)
{
    levelNumber = lvl;
    spotNumber = num;
    allowedType = type;
    parkedVehicle = nullptr;
    entryTime = 0;
    entryTimeStr = "";
}
bool ParkingSpot::isAvailable()
{
    return parkedVehicle == nullptr;
}
bool ParkingSpot::canFitVehicle(Vehicle *v)
{
    VehicleType vt = v->getType();

    if (vt == VehicleType::MOTORCYCLE)
        return allowedType == VehicleType::MOTORCYCLE;

    if (vt == VehicleType::CAR)
        return allowedType == VehicleType::CAR || allowedType == VehicleType::TRUCK;

    if (vt == VehicleType::TRUCK)
        return allowedType == VehicleType::TRUCK;

    return false;
}
bool ParkingSpot::parkVehicle(Vehicle *v)
{
    if (isAvailable() == false || canFitVehicle(v) == false)
        return false;

    parkedVehicle = v;
    entryTime = time(0);
    entryTimeStr = getRealTime();

    cout << "  Vehicle Type : " << v->getVehicleTypeStr() << endl;
    cout << "  Entry Time   : " << entryTimeStr << endl;
    return true;
}
Vehicle *ParkingSpot::removeVehicle(int &hoursOut)
{
    if (parkedVehicle == nullptr)
    {
        hoursOut = 0;
        return nullptr;
    }
    string exitTimeStr = getRealTime();
    time_t exitTime = time(0);
    double totalSeconds = difftime(exitTime, entryTime);
    int actualHours = (int)totalSeconds / 3600;
    int actualMinutes = ((int)totalSeconds % 3600) / 60;
    int actualSeconds = (int)totalSeconds % 60;
    hoursOut = (int)ceil(totalSeconds / 3600.0);
    if (hoursOut == 0)
        hoursOut = 1;
    cout << "  Vehicle Type    : " << parkedVehicle->getVehicleTypeStr() << endl;
    cout << "  Number Plate    : " << parkedVehicle->getPlate() << endl;
    cout << "  Entry Time      : " << entryTimeStr << endl;
    cout << "  Exit  Time      : " << exitTimeStr << endl;
    cout << "  Actual Duration : " << actualHours << " hr(s) "
         << actualMinutes << " min(s) "
         << actualSeconds << " sec(s)" << endl;
    cout << "  Billed Hours    : " << hoursOut
         << " hr(s) (minimum 1 hr charged)" << endl;
    Vehicle *v = parkedVehicle;
    parkedVehicle = nullptr;
    entryTime = 0;
    entryTimeStr = "";
    return v;
}
string ParkingSpot::getParkedVehicleInfo()
{
    if (parkedVehicle == nullptr)
        return "";

    return "  Spot : " + getPosition() + "\n" + "  Vehicle Type : " + parkedVehicle->getVehicleTypeStr() + "\n" + "  Number Plate : " + parkedVehicle->getPlate() + "\n" + "  Parked Since : " + entryTimeStr + "\n";
}
string ParkingSpot::getPlate()
{
    if (parkedVehicle != nullptr)
        return parkedVehicle->getPlate();
    return "";
}
string ParkingSpot::getPosition()
{
    return "L" + to_string(levelNumber) + "-S" + to_string(spotNumber);
}