#include <iostream>
#include <string>
#include <regex>
#include "ParkingLot.h"
using namespace std;
bool isValidPlate(string plate)
{
    for (int i = 0; i < plate.size(); i++)
    {
        plate[i] = toupper(plate[i]);
    }
    regex standardFormat("^[A-Z]{2}[0-9]{2}[A-Z]{2}[0-9]{4}$");
    regex bhFormat("^[0-9]{2}BH[0-9]{4}[A-Z]{2}$");
    if (regex_match(plate, standardFormat) || regex_match(plate, bhFormat))
        return true;
    return false;
}
string formatPlate(string plate)
{
    for (int i = 0; i < plate.size(); i++)
    {
        plate[i] = toupper(plate[i]);
    }
    return plate;
}
int main()
{
    ParkingLot *lot = ParkingLot::getInstance();
    
    lot->addLevel(Level(1, 3, VehicleType::MOTORCYCLE, 10)); 
    lot->addLevel(Level(2, 3, VehicleType::CAR, 20));        
    lot->addLevel(Level(3, 3, VehicleType::TRUCK, 30));      
    int choice;
    while (true)
    {
          
        cout << "\n  Current Time : " << getRealTime() << endl;
        cout << "1. Entry" << endl;
        cout << "2. Exit" << endl;
        cout << "3. Show Availability" << endl;
        cout << "4. Track Parked Vehicles" << endl;
        cout << "5. Quit" << endl;
        cout << "Choose: ";
        cin >> choice;
        if (cin.fail() || choice < 1 || choice > 5)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  Please enter a valid option (1-5)" << endl;
            continue;
        }
        if (choice == 1)
        {
            int type;
            cout << "Vehicle type (1:Bike  2:Car  3:Truck): ";
            cin >> type;

            if (cin.fail() || type < 1 || type > 3)
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "  [!] Invalid type! Enter 1, 2 or 3 only." << endl;
                continue;
            }
            string plate;
            while (true)
            {
                cout << "Enter vehicle number" << endl;
                cout << "  Format 1 (Standard) : TN01AB1234" << endl;
                cout << "  Format 2 (BH Series): 22BH1234AA" << endl;
                cout << "  Plate : ";
                cin >> plate;
                if (isValidPlate(plate) == false)
                {
                    cout << "  Invalid plate format!" << endl;
                    cout << "  Please follow Indian number plate format." << endl;
                    continue; 
                }

                break; 
            }
            plate = formatPlate(plate);
            Vehicle *v = nullptr;
            if (type == 1)
                v = new Motorcycle(plate);
            else if (type == 2)
                v = new Car(plate);
            else
                v = new Truck(plate);
            lot->parkVehicle(v);
            lot->showAvailability();
        }
        else if (choice == 2)
        {

            string plate;
            while (true)
            {
                cout << "Enter vehicle number" << endl;
                cout << "  Format 1 (Standard) : TN01AB1234" << endl;
                cout << "  Format 2 (BH Series): 22BH1234AA" << endl;
                cout << "  Plate : ";
                cin >> plate;
                if (isValidPlate(plate) == false)
                {
                    cout << "  Invalid plate format!" << endl;
                    cout << "  Please follow Indian number plate format." << endl;
                    continue;
                }

                break; 
            }
            plate = formatPlate(plate);
            Vehicle *v = lot->unparkVehicle(plate);
            if (v != nullptr)
            {
                delete v;
                lot->showAvailability();
            }
        }
        else if (choice == 3)
        {
            lot->showAvailability();
}
        else if (choice == 4)
        {
            lot->trackVehicles();
        }
        else if (choice == 5)
        {
            cout << "  Goodbye! Thank you for parking with us." << endl;
            break;
        }
    }
    lot->destroy();
    return 0;
}