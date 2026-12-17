//parking lot
#include <iostream>
#include <vector>
#include <unordered_map>
#include <ctime>

using namespace std;

// ================= VEHICLE =================

enum VehicleType {
    BIKE,
    CAR,
    TRUCK
};

// Abstract Vehicle class
class Vehicle {
protected:
    string vehicleNumber;
    VehicleType type;

public:
// Constructor->Object bante hi automatically call hota hai.
    Vehicle(string number, VehicleType type)
        : vehicleNumber(number), type(type) {}

    virtual ~Vehicle() {} //agar humne destructor ko virtual nahi banaya to derived class ka destructor call nahi hoga aur memory leak ho sakta hai. 
    ///ex--agar humne bike class ka object banaya aur usko delete kiya to bike class ka destructor call nahi hoga aur memory leak ho sakta hai.

    //getter methods
    VehicleType getType() {
        return type;
    }
    //getter method for vehicle number
    string getVehicleNumber() {
        return vehicleNumber;
    }
};

class Bike : public Vehicle {
public:
    Bike(string number) : Vehicle(number, BIKE) {}
};

class Car : public Vehicle {
public:
    Car(string number) : Vehicle(number, CAR) {}
};

class Truck : public Vehicle {
public:
    Truck(string number) : Vehicle(number, TRUCK) {}
};

// ================= PARKING SPOT =================

// Abstract ParkingSpot class

class ParkingSpot {
protected:
    int spotId;
    bool occupied;

public:
// Constructor that initializes the spot ID and sets the occupied status to false
    ParkingSpot(int id) {
        spotId = id;
        occupied = false;
    }
// Virtual destructor to ensure proper cleanup of derived classes

    virtual ~ParkingSpot() {}

    virtual bool canFitVehicle(Vehicle* vehicle) = 0;

    bool isAvailable() {
        return !occupied;
    }

    void parkVehicle() {
        occupied = true;
    }

    void removeVehicle() {
        occupied = false;
    }

    int getSpotId() {
        return spotId;
    }
};

class BikeSpot : public ParkingSpot {
public:
    BikeSpot(int id) : ParkingSpot(id) {}

    bool canFitVehicle(Vehicle* vehicle) override {
        return vehicle->getType() == BIKE;
    }
};

class CarSpot : public ParkingSpot {
public:
    CarSpot(int id) : ParkingSpot(id) {}

    bool canFitVehicle(Vehicle* vehicle) override {
        return vehicle->getType() == CAR;
    }
};

class TruckSpot : public ParkingSpot {
public:
    TruckSpot(int id) : ParkingSpot(id) {}

    bool canFitVehicle(Vehicle* vehicle) override {
        return vehicle->getType() == TRUCK;
    }
};

// ================= TICKET =================

class Ticket {
private:
    int ticketId;
    Vehicle* vehicle;
    ParkingSpot* spot;
    time_t entryTime;

public:
    Ticket(int id, Vehicle* v, ParkingSpot* s) {
        ticketId = id;
        vehicle = v;
        spot = s;
        entryTime = time(nullptr);
    }

    int getTicketId() {
        return ticketId;
    }

    Vehicle* getVehicle() {
        return vehicle;
    }

    ParkingSpot* getSpot() {
        return spot;
    }

    time_t getEntryTime() {
        return entryTime;
    }
};

// ================= PRICING STRATEGY =================

class PricingStrategy {
public:
    virtual double calculateFee(int hours) = 0;
    virtual ~PricingStrategy() {}
};

class BikePricing : public PricingStrategy {
public:
    double calculateFee(int hours) override {
        return hours * 10;
    }
};

class CarPricing : public PricingStrategy {
public:
    double calculateFee(int hours) override {
        return hours * 20;
    }
};

class TruckPricing : public PricingStrategy {
public:
    double calculateFee(int hours) override {
        return hours * 30;
    }
};

// ================= PARKING FLOOR =================

class ParkingFloor {
private:
    int floorNumber;
    vector<ParkingSpot*> spots;

public:
    ParkingFloor(int number) {
        floorNumber = number;
    }

    void addSpot(ParkingSpot* spot) {
        spots.push_back(spot);
    }

    ParkingSpot* getAvailableSpot(Vehicle* vehicle) {

        for (auto spot : spots) {

            if (spot->isAvailable() &&
                spot->canFitVehicle(vehicle)) {

                return spot;
            }
        }

        return nullptr;
    }

    int getFloorNumber() {
        return floorNumber;
    }
};

// ================= PARKING LOT =================

class ParkingLot {
private:
    vector<ParkingFloor*> floors;

    unordered_map<int, Ticket*> activeTickets;

    int ticketCounter;

public:
    ParkingLot() {
        ticketCounter = 1;
    }

    void addFloor(ParkingFloor* floor) {
        floors.push_back(floor);
    }

    Ticket* parkVehicle(Vehicle* vehicle) {

        for (auto floor : floors) {

            ParkingSpot* spot =
                floor->getAvailableSpot(vehicle);

            if (spot != nullptr) {

                spot->parkVehicle();

                Ticket* ticket =
                    new Ticket(ticketCounter++,
                               vehicle,
                               spot);

                activeTickets[ticket->getTicketId()] =
                    ticket;

                cout << "Vehicle Parked Successfully\n";
                cout << "Ticket ID : "
                     << ticket->getTicketId() << endl;

                cout << "Spot ID : "
                     << spot->getSpotId() << endl;

                return ticket;
            }
        }

        cout << "No Parking Spot Available\n";

        return nullptr;
    }

    void unparkVehicle(int ticketId) {

        if (activeTickets.find(ticketId) ==
            activeTickets.end()) {

            cout << "Invalid Ticket\n";
            return;
        }

        Ticket* ticket =
            activeTickets[ticketId];

        time_t exitTime = time(nullptr);

        int hours =
            (exitTime -
             ticket->getEntryTime()) / 3600;

        if (hours == 0)
            hours = 1;

        PricingStrategy* strategy = nullptr;

        VehicleType type =
            ticket->getVehicle()->getType();

        if (type == BIKE)
            strategy = new BikePricing();

        else if (type == CAR)
            strategy = new CarPricing();

        else
            strategy = new TruckPricing();

        double fee =
            strategy->calculateFee(hours);

        ticket->getSpot()->removeVehicle();

        cout << "\nVehicle Exited\n";
        cout << "Ticket ID : "
             << ticketId << endl;

        cout << "Parking Fee : "
             << fee << endl;

        activeTickets.erase(ticketId);

        delete strategy;
    }
};

// ================= MAIN =================

int main() {

    ParkingLot parkingLot;

    ParkingFloor* floor1 =
        new ParkingFloor(1);

    floor1->addSpot(new BikeSpot(1));
    floor1->addSpot(new BikeSpot(2));

    floor1->addSpot(new CarSpot(3));
    floor1->addSpot(new CarSpot(4));

    floor1->addSpot(new TruckSpot(5));

    parkingLot.addFloor(floor1);

    Vehicle* bike =
        new Bike("UP93AA1111");

    Vehicle* car =
        new Car("UP32BB2222");

    Vehicle* truck =
        new Truck("UP78CC3333");

    Ticket* t1 =
        parkingLot.parkVehicle(bike);

    Ticket* t2 =
        parkingLot.parkVehicle(car);

    Ticket* t3 =
        parkingLot.parkVehicle(truck);

    cout << "\n---------------\n";

    parkingLot.unparkVehicle(
        t2->getTicketId());

    return 0;
}