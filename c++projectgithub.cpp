#include <iostream>
#include <string>
using namespace std;

class Vehicle {
private:
    string brand;
    string model;
    int year;
    string number;
    string type;

public:
    Vehicle() : brand("Unknown"), model("Unknown"), year(0), number("Not Assigned"), type("Unknown") {}

    Vehicle(string b, string m, int y, string num, string t)
        : brand(b), model(m), year(y), number(num), type(t) {}

    void showDetails() const {
        cout << "Brand: " << brand << ", Model: " << model << ", Year: " << year << endl;
        cout << "Vehicle Number: " << number << ", Type: " << type << endl;
    }

    string getType() const { return type; }
};

double calculateFee(string vehicleType, int hours = 1) {
    double rate;
    if (vehicleType == "car") rate = 20.0;
    else if (vehicleType == "bike") rate = 10.0;
    else if (vehicleType == "truck") rate = 30.0;
    else {
        cout << "Invalid vehicle type!" << endl;
        return 0.0;
    }
    return rate * hours;
}

class ParkingSpot {
private:
    int spotNumber;

public:
    ParkingSpot(int num) : spotNumber(num) {}

    friend void showSpotNumber(ParkingSpot p);
};

void showSpotNumber(ParkingSpot p) {
    cout << "This is Parking Spot number: " << p.spotNumber << endl;
}

class ParkingSlot {
private:
    int slotID;
    int vehicleCount;
    bool isOccupied;

public:
    ParkingSlot(int id) : slotID(id), vehicleCount(0), isOccupied(false) {}

    void display() const {
        cout << "Slot ID: " << slotID
             << " | Vehicles: " << vehicleCount
             << " | Status: " << (isOccupied ? "Occupied" : "Free") << endl;
    }

    ParkingSlot& operator++() {
        if (!isOccupied) {
            cout << "Cannot add vehicle. Slot is free.\n";
        } else {
            ++vehicleCount;
            cout << "Vehicle added to slot " << slotID << ".\n";
        }
        return *this;
    }

    ParkingSlot& operator--() {
        if (vehicleCount > 0) {
            --vehicleCount;
            cout << "Vehicle removed from slot " << slotID << ".\n";
        } else {
            cout << "No vehicles to remove.\n";
        }
        return *this;
    }

    void operator!() {
        isOccupied = !isOccupied;
        cout << "Slot " << slotID << " status changed to "
             << (isOccupied ? "Occupied" : "Free") << ".\n";
    }
};

class ParkingEntity {
protected:
    string lotID;

public:
    ParkingEntity(string id) : lotID(id) {}

    virtual void displayInfo() const {
        cout << "Parking Entity ID: " << lotID << endl;
    }
};

class ParkingLot : public ParkingEntity {
protected:
    int capacity;
    int vehiclesParked;
    static int totalVehicles;

public:
    ParkingLot(string id, int cap, int parked)
        : ParkingEntity(id), capacity(cap), vehiclesParked(parked) {
        totalVehicles += parked;
    }

    void display() const {
        cout << "Lot ID: " << lotID
             << " | Capacity: " << capacity
             << " | Vehicles Parked: " << vehiclesParked << endl;
    }

    static void displayTotalVehicles() {
        cout << "Total Vehicles Parked Across All Lots: " << totalVehicles << endl;
    }

    ParkingLot operator+(const ParkingLot& other) {
        string newID = lotID + "+" + other.lotID;
        int newCapacity = capacity + other.capacity;
        int newParked = vehiclesParked + other.vehiclesParked;
        return ParkingLot(newID, newCapacity, newParked);
    }
};

int ParkingLot::totalVehicles = 0;
class SecuritySystem {
protected:
    int cameras;

public:
    SecuritySystem(int cam) : cameras(cam) {}

    void displaySecurity() const {
        cout << "Security Cameras: " << cameras << endl;
    }
};

class SmartParkingLot : public ParkingLot, public SecuritySystem {
public:
    SmartParkingLot(string id, int cap, int parked, int cam)
        : ParkingLot(id, cap, parked), SecuritySystem(cam) {}

    int getVacantSpots() const {
        return capacity - vehiclesParked;
    }

    void displaySmartInfo() const {
        display();
        cout << "Vacant Spots: " << getVacantSpots() << endl;
        displaySecurity();
    }
};


int main() {
    cout << "---- Vehicle Parking Management System ----\n";

    Vehicle car1("Toyota", "Corolla", 2020, "KA01AB1234", "car");
    Vehicle bike("Honda", "Activa", 2021, "KA02XY5678", "bike");

    car1.showDetails();
    bike.showDetails();

    int hours = 3;
    cout << "\nParking Fee for " << car1.getType() << ": ?" << calculateFee(car1.getType(), hours) << endl;
    cout << "Parking Fee for " << bike.getType() << ": ?" << calculateFee(bike.getType(), hours) << endl;

    ParkingSpot p1(101);
    showSpotNumber(p1);
    ParkingSlot slot1(101);
    slot1.display();
    !slot1;
    ++slot1;
    ++slot1;
    slot1.display();
    --slot1;
    !slot1;
    slot1.display();

    SmartParkingLot lotA("A1", 100, 60, 5);
    SmartParkingLot lotB("B2", 80, 50, 3);
    ParkingLot mergedLot = lotA + lotB;

    cout << "\nMerged Parking Lot Details:\n";
    mergedLot.display();

    cout << "\n--- Smart Lot Details ---\n";
    lotA.displaySmartInfo();
    lotB.displaySmartInfo();

    cout << "\n--- Static Function Output ---\n";
    ParkingLot::displayTotalVehicles();

    return 0;
}
