THIS ASSIGNMENT IS DONE DURING THE TRAINING PHASE
Folder structure:
parking-lot-system
            VehicleType.h ------------------> enum class
            Vehicle.h-----------------------> Abstract Base Class
            Vehicle.cpp --------------------> Implementation of both the classes
            ParkingSpot.h ------------------> Takes care of parking the vehicles(available spaces,parking and unparking)
            ParkingSpot.cpp ----------------> Billing and Tracking of vehicles
            Level.h ------------------------> Manages all parking activities
            Level.cpp ----------------------> Manages for each level
            ParkingLot.h -------------------> Singleton class
            ParkingLot.cpp -----------------> Coordination logic
            main.cpp------------------------> Final implemenntation of all classes
    
OOPS CONCEPTS:

Singleton Pattern:
Only one ParkingLot object can exist throughout the program. This makes sure all levels and spots are managed from a single point.

Abstraction:
Vehicle is an abstract base class. You cannot create a Vehicle object directly — you have to use Car, Motorcycle or Truck.

Inheritance:
Car,Motorcycle and Truck all inherit from Vehicle. This is Hierarchical Inheritance — one parent, multiple children.

Encapsulation:
All class data is kept private or protected. Outside code can only access it through proper getter and setter methods.

Single Responsibility:
Each class handles only its own job. ParkingSpot handles one spot. Level handles a floor. ParkingLot handles the whole system. Billing is handled inside ParkingSpot.

SHORT SUMMARY :

Supports 3 types of vehicles — Bikes, Cars and Trucks
Multiple levels in the parking lot, each with its own hourly rate
Automatically assigns the best available spot based on vehicle type
Records real world entry and exit time
Calculates actual duration and billed hours separately
Minimum 1 hour is billed
Validates Indian number plate format
Tracks all currently parked vehicles with their details
Prevents same vehicle from parking twicefor
Shows live availability after every entry and exit
Allows cars to park on the trucks spot if the parking is full