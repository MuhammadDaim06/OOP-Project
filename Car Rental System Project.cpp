#include <iostream>
#include <string>
using namespace std;

// Base class
class Vehicle {
protected:
    int id;
    string brand;
    string model;
    int year;
    double dailyRate;
    bool available;

public:
    Vehicle(int i, string b, string m, int y, double r) {
        id = i;
        brand = b;
        model = m;
        year = y;
        dailyRate = r;
        available = true;
    }

    virtual ~Vehicle() {}

    int getID() { return id; }
    string getBrand() { return brand; }
    string getModel() { return model; }
    double getRate() { return dailyRate; }
    bool isAvailable() { return available; }

    void setAvailable(bool status) { available = status; }
    void setRate(double r) { dailyRate = r; }

    virtual string getType() = 0;
    virtual double calcRent(int days) = 0;

    virtual void show() {
        cout << "ID     : " << id << endl;
        cout << "Type   : " << getType() << endl;
        cout << "Brand  : " << brand << endl;
        cout << "Model  : " << model << endl;
        cout << "Year   : " << year << endl;
        cout << "Rate   : Rs " << dailyRate << " per day" << endl;
        if (available)
            cout << "Status : Available" << endl;
        else
            cout << "Status : Rented" << endl;
    }
};

// Derived class 1
class Car : public Vehicle {
    string fuel;

public:
    Car(int i, string b, string m, int y, double r, string f) : Vehicle(i, b, m, y, r) {
        fuel = f;
    }

    string getType() { return "Car"; }

    double calcRent(int days) {
        return dailyRate * days;
    }

    void show() {
        Vehicle::show();
        cout << "Fuel   : " << fuel << endl;
    }
};

// Derived class 2
class LuxuryCar : public Vehicle {
    string features;

public:
    LuxuryCar(int i, string b, string m, int y, double r, string f) : Vehicle(i, b, m, y, r) {
        features = f;
    }

    string getType() { return "Luxury Car"; }

    double calcRent(int days) {
        double total = dailyRate * days;
        if (days > 3)
            total = total + (days - 3) * 500;
        return total;
    }

    void show() {
        Vehicle::show();
        cout << "Extra  : " << features << endl;
    }
};

// Customer class
class Customer {
    int id;
    string name;
    string cnic;
    string phone;

public:
    Customer(int i, string n, string c, string p) {
        id = i;
        name = n;
        cnic = c;
        phone = p;
    }

    int getID() { return id; }
    string getName() { return name; }

    void show() {
        cout << "Customer ID : " << id << endl;
        cout << "Name        : " << name << endl;
        cout << "CNIC        : " << cnic << endl;
        cout << "Phone       : " << phone << endl;
    }
};

// Rental class
class Rental {
    int rentalID;
    Customer* customer;
    Vehicle* vehicle;
    int days;
    double totalCost;
    bool active;

public:
    Rental(int rid, Customer* c, Vehicle* v, int d) {
        rentalID = rid;
        customer = c;
        vehicle = v;
        days = d;
        active = true;
        totalCost = vehicle->calcRent(days);
        vehicle->setAvailable(false);
    }

    int getID() { return rentalID; }
    bool isActive() { return active; }

    void returnCar() {
        active = false;
        vehicle->setAvailable(true);
    }

    void printReceipt() {
        cout << "\n===== RENTAL RECEIPT =====" << endl;
        cout << "Rental ID   : " << rentalID << endl;
        if (active)
            cout << "Status      : Active" << endl;
        else
            cout << "Status      : Returned" << endl;
        cout << "\nCustomer Info:" << endl;
        customer->show();
        cout << "\nVehicle Info:" << endl;
        vehicle->show();
        cout << "\nDays Rented : " << days << endl;
        cout << "Total Cost  : Rs " << totalCost << endl;
        cout << "==========================" << endl;
    }
};

// Global arrays (simple approach)
Vehicle* fleet[10];
Customer* customers[50];
Rental* rentals[50];

int totalVehicles = 0;
int totalCustomers = 0;
int totalRentals = 0;
int nextCustomerID = 101;
int nextRentalID = 2001;

Vehicle* findVehicle(int id) {
    for (int i = 0; i < totalVehicles; i++) {
        if (fleet[i]->getID() == id)
            return fleet[i];
    }
    return NULL;
}

void showAllVehicles() {
    cout << "\n--- All Vehicles ---" << endl;
    for (int i = 0; i < totalVehicles; i++) {
        cout << endl;
        fleet[i]->show();
        cout << endl;
    }
}

void showAvailableVehicles() {
    cout << "\n--- Available Vehicles ---" << endl;
    bool found = false;
    for (int i = 0; i < totalVehicles; i++) {
        if (fleet[i]->isAvailable()) {
            cout << endl;
            fleet[i]->show();
            cout << endl;
            found = true;
        }
    }
    if (!found)
        cout << "No vehicles available right now." << endl;
}

void registerVehicle() {
    cout << "\n--- Register New Vehicle ---" << endl;

    int id, year, type;
    string brand, model, fuel;
    double rate;

    cout << "Enter Vehicle ID   : "; cin >> id;

    if (findVehicle(id) != NULL) {
        cout << "Error: Vehicle ID already exists." << endl;
        return;
    }

    cin.ignore();
    cout << "Enter Brand        : "; getline(cin, brand);
    cout << "Enter Model        : "; getline(cin, model);
    cout << "Enter Year         : "; cin >> year;
    cout << "Enter Daily Rate   : "; cin >> rate;
    cout << "Enter Type (1=Car, 2=Luxury Car) : "; cin >> type;

    if (type == 1) {
        cin.ignore();
        cout << "Enter Fuel Type    : "; getline(cin, fuel);
        fleet[totalVehicles] = new Car(id, brand, model, year, rate, fuel);
        totalVehicles++;
        cout << "Vehicle added successfully." << endl;
    } else if (type == 2) {
        cin.ignore();
        string features;
        cout << "Enter Features     : "; getline(cin, features);
        fleet[totalVehicles] = new LuxuryCar(id, brand, model, year, rate, features);
        totalVehicles++;
        cout << "Vehicle added successfully." << endl;
    } else {
        cout << "Invalid type entered." << endl;
    }
}

void rentVehicle() {
    cout << "\n--- Rent a Vehicle ---" << endl;

    showAvailableVehicles();

    string name, cnic, phone;
    cin.ignore();
    cout << "\nEnter Your Name    : "; getline(cin, name);
    cout << "Enter CNIC         : "; getline(cin, cnic);
    cout << "Enter Phone        : "; getline(cin, phone);

    int cid = nextCustomerID++;
    customers[totalCustomers] = new Customer(cid, name, cnic, phone);
    totalCustomers++;
    cout << "Your Customer ID   : " << cid << endl;

    int vid, days;
    cout << "Enter Vehicle ID   : "; cin >> vid;
    cout << "Enter Days         : "; cin >> days;

    Vehicle* v = findVehicle(vid);

    if (v == NULL) {
        cout << "Error: Vehicle not found." << endl;
        return;
    }
    if (!v->isAvailable()) {
        cout << "Error: Vehicle is already rented." << endl;
        return;
    }
    if (days <= 0) {
        cout << "Error: Days must be more than 0." << endl;
        return;
    }

    rentals[totalRentals] = new Rental(nextRentalID++, customers[totalCustomers - 1], v, days);
    totalRentals++;
    cout << "Vehicle rented successfully." << endl;
    rentals[totalRentals - 1]->printReceipt();
}

void returnVehicle() {
    cout << "\n--- Return a Vehicle ---" << endl;
    int rid;
    cout << "Enter Rental ID    : "; cin >> rid;

    for (int i = 0; i < totalRentals; i++) {
        if (rentals[i]->getID() == rid && rentals[i]->isActive()) {
            rentals[i]->returnCar();
            cout << "Vehicle returned successfully. Rental " << rid << " closed." << endl;
            return;
        }
    }
    cout << "Error: No active rental found with this ID." << endl;
}

void updateRate() {
    cout << "\n--- Update Vehicle Rate ---" << endl;
    showAllVehicles();

    int id;
    double newRate;
    cout << "Enter Vehicle ID   : "; cin >> id;

    Vehicle* v = findVehicle(id);
    if (v == NULL) {
        cout << "Error: Vehicle not found." << endl;
        return;
    }

    cout << "Current Rate       : Rs " << v->getRate() << " per day" << endl;
    cout << "Enter New Rate     : Rs "; cin >> newRate;

    if (newRate <= 0) {
        cout << "Error: Rate must be greater than 0." << endl;
        return;
    }

    v->setRate(newRate);
    cout << "Rate updated successfully." << endl;
}

int main() {
    // 5 pre-loaded cars
    fleet[0] = new Car(1, "Suzuki", "Alto", 2023, 2500, "Petrol");
    fleet[1] = new Car(2, "Toyota", "Corolla Grande", 2023, 5500, "Petrol");
    fleet[2] = new Car(3, "Honda", "City", 2022, 4500, "Petrol");
    fleet[3] = new Car(4, "Toyota", "Yaris", 2023, 4000, "Petrol");
    fleet[4] = new LuxuryCar(5, "Toyota", "Fortuner", 2023, 9000, "Sunroof, Leather Seats");
    totalVehicles = 5;

    int choice;

    do {
        cout << "\n===== CAR RENTAL SYSTEM =====" << endl;
        cout << "1. View All Vehicles" << endl;
        cout << "2. View Available Vehicles" << endl;
        cout << "3. Register New Vehicle" << endl;
        cout << "4. Rent a Vehicle" << endl;
        cout << "5. Return a Vehicle" << endl;
        cout << "6. Update Vehicle Rate" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice : ";
        cin >> choice;

        if (choice == 1)
            showAllVehicles();
        else if (choice == 2)
            showAvailableVehicles();
        else if (choice == 3)
            registerVehicle();
        else if (choice == 4)
            rentVehicle();
        else if (choice == 5)
            returnVehicle();
        else if (choice == 6)
            updateRate();
        else if (choice == 0)
            cout << "Goodbye!" << endl;
        else
            cout << "Invalid choice. Try again." << endl;

    } while (choice != 0);

    return 0;
}
