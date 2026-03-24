#ifndef VEHICLE_H
#define VEHICLE_H
#include <string>
#include "VehicleType.h"
using namespace std;
class Vehicle
{
protected:
    string numberPlate; 
    VehicleType type;    
public:
    Vehicle(string plate, VehicleType t);
    VehicleType getType();
    string getPlate();
    virtual string getVehicleTypeStr() = 0;
    virtual ~Vehicle();        
};
class Motorcycle : public Vehicle
{
public:
    Motorcycle(string plate);
    string getVehicleTypeStr() override;
};
class Car : public Vehicle
{
public:
    Car(string plate);
    string getVehicleTypeStr() override;
};
class Truck : public Vehicle
{
public:
    Truck(string plate);
    string getVehicleTypeStr() override;
};
#endif