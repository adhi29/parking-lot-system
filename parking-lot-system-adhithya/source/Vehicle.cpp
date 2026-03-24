#include "Vehicle.h"
Vehicle::Vehicle(string plate, VehicleType t)
{
    numberPlate = plate;
    type = t;
}
VehicleType Vehicle::getType() { return type; }
string Vehicle::getPlate() { return numberPlate; }
Vehicle::~Vehicle() {}

Motorcycle::Motorcycle(string plate) : Vehicle(plate, VehicleType::MOTORCYCLE) {}
string Motorcycle::getVehicleTypeStr() { return "Motorcycle"; }

Car::Car(string plate) : Vehicle(plate, VehicleType::CAR) {}
string Car::getVehicleTypeStr() { return "Car"; }

Truck::Truck(string plate) : Vehicle(plate, VehicleType::TRUCK) {}
string Truck::getVehicleTypeStr() { return "Truck"; }