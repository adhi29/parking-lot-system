#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

// VehicleType enum defines what kind of vehicles our parking lot supports
enum class VehicleType { MOTORCYCLE, CAR , TRUCK };

// ================================================================
// VEHICLE - Base class for all vehicle types
// We use this as a blueprint so Car, Motorcycle, Truck all share
// the same basic info: plate number and vehicle type
// ================================================================
class Vehicle {
protected:
	string licensePlate;  // the number plate of the vehicle
	VehicleType type;     // what kind of vehicle it is

public:
	// Constructor - every vehicle must have a plate and a type
	Vehicle(string plate, VehicleType t) {
		licensePlate = plate;
		type = t;
	}

	// Getter methods so other classes can read the vehicle info
	VehicleType getType() { return type; }
	string getPlate() { return licensePlate; }

	// Virtual destructor - important when deleting child class objects
	// through a base class pointer (avoids memory leaks)
	virtual ~Vehicle() {}
};

// Each of these classes just calls the parent Vehicle constructor
// with their specific VehicleType — simple and clean

class Motorcycle : public Vehicle {
public:
	Motorcycle(string plate) : Vehicle(plate, VehicleType::MOTORCYCLE) {}
};

class Car : public Vehicle {
public:
	Car(string plate) : Vehicle(plate, VehicleType::CAR) {}
};

class Truck : public Vehicle {
public:
	Truck(string plate) : Vehicle(plate, VehicleType::TRUCK) {}
};


// ================================================================
// PARKING SPOT - Represents one single parking space
// Knows which level it's on, its spot number, what vehicle type
// it allows, and which vehicle is currently parked in it
// ================================================================
class ParkingSpot {
private:
	int levelNumber;        // which level this spot belongs to
	int spotNumber;         // unique number of this spot on the level
	VehicleType allowedType; // only certain vehicle types can park here
	Vehicle* parkedVehicle; // pointer to the vehicle parked here (null if empty)
	time_t entryTime;       // records when the vehicle entered (used for billing)

public:
	// Constructor - sets up the spot with level, number and allowed type
	ParkingSpot(int lvl, int num, VehicleType type) {
		levelNumber = lvl;
		spotNumber = num;
		allowedType = type;
		parkedVehicle = nullptr; // no vehicle parked initially
		entryTime = 0;
	}

	// Returns true if no vehicle is parked here
	bool isAvailable() {
		return parkedVehicle == nullptr;
	}

	// Checks if a given vehicle is allowed to park in this spot
	// Rules:
	//   Motorcycle → only in motorcycle spots
	//   Car        → in car spots or truck spots (bigger space)
	//   Truck      → only in truck spots
	bool canFitVehicle(Vehicle* v) {
		VehicleType vt = v->getType();

		if (vt == VehicleType::MOTORCYCLE)
			return allowedType == VehicleType::MOTORCYCLE;

		if (vt == VehicleType::CAR)
			return allowedType == VehicleType::CAR || allowedType == VehicleType::TRUCK;

		if (vt == VehicleType::TRUCK)
			return allowedType == VehicleType::TRUCK;

		return false;
	}

	// Parks the vehicle in this spot and records the entry time
	// Returns false if spot is occupied or vehicle type doesn't fit
	bool parkVehicle(Vehicle* v) {
		if (isAvailable() == false || canFitVehicle(v) == false)
			return false;

		parkedVehicle = v;
		entryTime = time(0); // capture current time as entry time
		return true;
	}

	// Removes the vehicle from this spot
	// Calculates how many hours it was parked and passes it back via hoursOut
	// Returns the vehicle pointer so the caller can delete it (avoid memory leak)
	Vehicle* removeVehicle(int& hoursOut) {
		if (parkedVehicle == nullptr) {
			hoursOut = 0;
			return nullptr;
		}

		time_t exitTime = time(0);

		// Calculate hours parked — minimum 1 hour is charged
		hoursOut = (int)(difftime(exitTime, entryTime) / 3600) + 1;

		// Save vehicle reference before clearing the spot
		Vehicle* v = parkedVehicle;
		parkedVehicle = nullptr; // mark spot as empty
		entryTime = 0;
		return v;
	}

	// Returns the plate of the parked vehicle, or empty string if spot is empty
	string getPlate() {
		if (parkedVehicle != nullptr)
			return parkedVehicle->getPlate();
		return "";
	}

	// Returns a readable position like "L2-S3" (Level 2, Spot 3)
	string getPosition() {
		return "L" + to_string(levelNumber) + "-S" + to_string(spotNumber);
	}
};


// ================================================================
// LEVEL - Represents one floor of the parking lot
// Each level has multiple parking spots and its own hourly rate
// ================================================================
class Level {
private:
	int levelNumber;             // which floor this is (1, 2, 3...)
	vector<ParkingSpot> spots;   // list of all spots on this level
	int ratePerHour;             // billing rate for this level (Rs per hour)

public:
	// Constructor - creates the level and fills it with parking spots
	Level(int num, int count, VehicleType t, int rate) {
		levelNumber = num;
		ratePerHour = rate;

		// Create 'count' number of spots, all of the same allowed vehicle type
		for (int i = 0; i < count; i++) {
			spots.push_back(ParkingSpot(levelNumber, i + 1, t));
		}
	}

	// Checks if a vehicle with this plate is already parked on this level
	// Used to prevent duplicate parking of the same vehicle
	bool hasPlate(string plate) {
		for (int i = 0; i < spots.size(); i++) {
			if (spots[i].getPlate() == plate)
				return true;
		}
		return false;
	}

	// Tries to park the vehicle in the first available suitable spot
	// Returns true if successfully parked, false if no spot found
	bool parkVehicle(Vehicle* v) {
		for (int i = 0; i < spots.size(); i++) {
			if (spots[i].isAvailable() && spots[i].canFitVehicle(v)) {
				if (spots[i].parkVehicle(v)) {
					cout << "  Parked at " << spots[i].getPosition() << endl;
					return true; // stop after parking in first available spot
				}
			}
		}
		return false; // no suitable spot found on this level
	}

	// Finds the vehicle by plate number, removes it, calculates and shows bill
	// Returns the vehicle pointer so main() can delete it properly
	Vehicle* unparkVehicle(string plate) {
		for (int i = 0; i < spots.size(); i++) {

			// Look for an occupied spot with matching plate number
			if (spots[i].isAvailable() == false && spots[i].getPlate() == plate) {
				int hours = 0;
				Vehicle* v = spots[i].removeVehicle(hours);

				// Calculate total cost based on hours and level's rate
				int cost = hours * ratePerHour;

				// Print exit receipt
				cout << "  Exited from : " << spots[i].getPosition() << endl;
				cout << "  Duration    : " << hours << " hr(s)" << endl;
				cout << "  Total Cost  : Rs." << cost << endl;
				return v;
			}
		}
		return nullptr; // vehicle with this plate not found on this level
	}

	// Counts and displays how many spots are free on this level
	void showAvailability() {
		int freeSpots = 0;
		for (int i = 0; i < spots.size(); i++) {
			if (spots[i].isAvailable())
				freeSpots++;
		}
		cout << "  Level " << levelNumber << " : " << freeSpots << "/" << spots.size() << " spots free" << endl;
	}
};


// ================================================================
// PARKING LOT - The main controller of the entire system
// Uses Singleton pattern — only ONE parking lot object can exist
// Manages all levels and coordinates parking/unparking
// ================================================================
class ParkingLot {
private:
	static ParkingLot* instance; // the one and only instance
	vector<Level> levels;        // all floors of the parking lot

	// Private constructor — prevents creating object with 'new ParkingLot()'
	// This enforces the Singleton pattern
	ParkingLot() {}

public:
	// Returns the single instance of ParkingLot
	// Creates it the first time, reuses it every time after
	static ParkingLot* getInstance() {
		if (instance == nullptr)
			instance = new ParkingLot();
		return instance;
	}

	// Frees the memory used by the singleton at program end
	static void destroy() {
		delete instance;
		instance = nullptr;
	}

	// Adds a new floor/level to the parking lot
	void addLevel(Level level) {
		levels.push_back(level);
	}

	// Main entry logic — parks a vehicle in the first available level
	void parkVehicle(Vehicle* v) {

		// Step 1: Make sure this vehicle isn't already parked somewhere
		for (int i = 0; i < levels.size(); i++) {
			if (levels[i].hasPlate(v->getPlate())) {
				cout << "  [!] This vehicle is already parked!" << endl;
				return;
			}
		}

		// Step 2: Try each level until we find a suitable spot
		for (int i = 0; i < levels.size(); i++) {
			if (levels[i].parkVehicle(v))
				return; // successfully parked, stop searching
		}

		// Step 3: No spot found anywhere — parking is full
		cout << "  [!] Sorry, parking is full!" << endl;
	}

	// Main exit logic — finds vehicle by plate, removes and bills it
	Vehicle* unparkVehicle(string plate) {
		for (int i = 0; i < levels.size(); i++) {
			Vehicle* v = levels[i].unparkVehicle(plate);
			if (v != nullptr)
				return v; // found and removed successfully
		}

		// Plate not found in any level
		cout << "  [!] Vehicle not found!" << endl;
		return nullptr;
	}

	// Shows current free/total spots for every level
	void showAvailability() {
		cout << "\n-------- Availability --------" << endl;
		for (int i = 0; i < levels.size(); i++) {
			levels[i].showAvailability();
		}
		cout << "------------------------------" << endl;
	}
};

// Initialize static instance to null — no parking lot created yet
ParkingLot* ParkingLot::instance = nullptr;


// ================================================================
// MAIN - Entry point of the program
// Sets up the parking lot and runs the menu-driven interface
// ================================================================
int main() {

	// Get the single parking lot instance
	ParkingLot* lot = ParkingLot::getInstance();

	// Set up 3 levels — each for a specific vehicle type with different rates
	lot->addLevel(Level(1, 3, VehicleType::MOTORCYCLE, 10)); // Level 1: 3 bike spots @ Rs.10/hr
	lot->addLevel(Level(2, 3, VehicleType::CAR, 20));        // Level 2: 3 car spots  @ Rs.20/hr
	lot->addLevel(Level(3, 3, VehicleType::TRUCK, 30));      // Level 3: 3 truck spots @ Rs.30/hr

	int choice;

	// Keep showing the menu until user chooses to quit
	while (true) {
		cout << "\n1. Entry" << endl;
		cout << "2. Exit" << endl;
		cout << "3. Show Availability" << endl;
		cout << "4. Quit" << endl;
		cout << "Choose: ";
		cin >> choice;

		// Handle non-integer input or out-of-range option
		if (cin.fail() || choice < 1 || choice > 4) {
			cin.clear();              // reset cin error state
			cin.ignore(1000, '\n');   // flush leftover input from buffer
			cout << "  [!] Please enter a valid option (1-4)" << endl;
			continue;
		}

		// ── OPTION 1: Park a new vehicle ──
		if (choice == 1) {
			int type;
			cout << "Vehicle type (1:Bike  2:Car  3:Truck): ";
			cin >> type;

			// Validate vehicle type BEFORE asking for plate number
			// If invalid, restart loop — user never reaches plate input
			if (cin.fail() || type < 1 || type > 3) {
				cin.clear();
				cin.ignore(1000, '\n');
				cout << "  [!] Invalid type! Please enter 1, 2 or 3 only." << endl;
				continue;
			}

			string plate;
			cout << "Enter vehicle number: ";
			cin >> plate;

			// Create the correct vehicle object based on type chosen
			Vehicle* v = nullptr;
			if (type == 1)
				v = new Motorcycle(plate);
			else if (type == 2)
				v = new Car(plate);
			else
				v = new Truck(plate);

			// Attempt to park and show updated availability
			lot->parkVehicle(v);
			lot->showAvailability();
		}

		// ── OPTION 2: Remove a parked vehicle and print bill ──
		else if (choice == 2) {
			string plate;
			cout << "Enter vehicle number: ";
			cin >> plate;

			// unparkVehicle returns the pointer so we can delete it
			// Deleting prevents memory leak since we used 'new' during entry
			Vehicle* v = lot->unparkVehicle(plate);
			if (v != nullptr) {
				delete v; // free the memory
				lot->showAvailability();
			}
		}

		// ── OPTION 3: Just display how many spots are free ──
		else if (choice == 3) {
			lot->showAvailability();
		}

		// ── OPTION 4: Exit the program ──
		else if (choice == 4) {
			cout << "  Goodbye! Thank you." << endl;
			break;
		}
	}

	// Clean up the singleton instance before program ends
	lot->destroy();
	return 0;
}