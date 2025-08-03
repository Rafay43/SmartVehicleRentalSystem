// Smart Vehicle Rental Management System (with Inheritance, Polymorphism, and Extended Features)
#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <sstream>
using namespace std;

// User credentials
string loginUsername = "admin";
string loginPassword = "1234";

bool login() {
    string user, pass;
    cout << "\n===== Login Required =====\n";
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;
    if (user == loginUsername && pass == loginPassword) {
        cout << "\nLogin successful!\n";
        return true;
    } else {
        cout << "\nInvalid credentials. Exiting...\n";
        return false;
    }
}

// Base class Vehicle
class Vehicle {
protected:
    int id;
    string name;
    string brand;
    string model;
    float pricePerDay;
    bool isAvailable;
    bool needsMaintenance;

public:
    Vehicle() {
        id = 0;
        name = "";
        brand = "";
        model = "";
        pricePerDay = 0;
        isAvailable = true;
        needsMaintenance = false;
    }

    virtual void inputVehicle() {
        cout << "Enter Vehicle ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Brand: ";
        getline(cin, brand);
        cout << "Enter Model: ";
        getline(cin, model);
        cout << "Enter Price per Day: ";
        cin >> pricePerDay;
    }

    virtual void displayVehicle() {
        cout << "ID: " << id << " | Name: " << name << " | Brand: " << brand << " | Model: " << model << " | Price/Day: " << pricePerDay;
        cout << " | Status: " << (isAvailable ? "Available" : "Rented") << " | Maintenance: " << (needsMaintenance ? "Yes" : "No") << endl;
    }

    int getId() { return id; }
    float getPrice() { return pricePerDay; }
    virtual string getType() { return "Generic Vehicle"; }

    virtual string toFileString() {
        ostringstream oss;
        oss << id << "|" << pricePerDay << "|" << name << "|" << brand << "|" << model << "|" << getType()
            << "|" << (isAvailable ? "1" : "0") << "|" << (needsMaintenance ? "1" : "0");
        return oss.str();
    }

    void setAvailable(bool status) { isAvailable = status; }
    bool getAvailable() { return isAvailable; }
    void setMaintenance(bool status) { needsMaintenance = status; }
    bool getMaintenance() { return needsMaintenance; }

    void setId(int val) { id = val; }
    void setPrice(float val) { pricePerDay = val; }
    void setName(string val) { name = val; }
    void setBrand(string val) { brand = val; }
    void setModel(string val) { model = val; }
};

class Car : public Vehicle {
public:
    void inputVehicle() override {
        cout << "\n[Adding Car]\n";
        Vehicle::inputVehicle();
    }
    void displayVehicle() override {
        cout << "[Car] ";
        Vehicle::displayVehicle();
    }
    string getType() override { return "Car"; }
};

class Bike : public Vehicle {
public:
    void inputVehicle() override {
        cout << "\n[Adding Bike]\n";
        Vehicle::inputVehicle();
    }
    void displayVehicle() override {
        cout << "[Bike] ";
        Vehicle::displayVehicle();
    }
    string getType() override { return "Bike"; }
};

Vehicle* vehicles[100];
int vehicleCount = 0;

void saveToFile() {
    ofstream file("vehicles.txt");
    for (int i = 0; i < vehicleCount; i++) {
        file << vehicles[i]->toFileString() << endl;
    }
    file.close();
}

void logRental(int id, int days, float total) {
    ofstream log("rental_logs.txt", ios::app);
    time_t now = time(0);
    char* dt = ctime(&now);
    log << "VehicleID: " << id << ", Days: " << days << ", Total: " << total << ", Date: " << dt;
    log.close();
}

void loadFromFile() {
    ifstream file("vehicles.txt");
    string line;
    vehicleCount = 0;
    while (getline(file, line)) {
        int id;
        float price;
        string name, brand, model, type;
        bool isAvailable = true;
        bool needsMaintenance = false;

        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);
        size_t p5 = line.find('|', p4 + 1);
        size_t p6 = line.find('|', p5 + 1);
        size_t p7 = line.find('|', p6 + 1);

        string idStr = line.substr(0, p1);
        string priceStr = line.substr(p1 + 1, p2 - p1 - 1);
        name = line.substr(p2 + 1, p3 - p2 - 1);
        brand = line.substr(p3 + 1, p4 - p3 - 1);
        model = line.substr(p4 + 1, p5 - p4 - 1);
        type = line.substr(p5 + 1, p6 - p5 - 1);
        isAvailable = (line.substr(p6 + 1, p7 - p6 - 1) == "1");
        needsMaintenance = (line.substr(p7 + 1) == "1");

        stringstream ss1(idStr), ss2(priceStr);
        ss1 >> id;
        ss2 >> price;

        Vehicle* v;
        if (type == "Car")
            v = new Car();
        else if (type == "Bike")
            v = new Bike();
        else
            v = new Vehicle();

        v->setId(id);
        v->setPrice(price);
        v->setName(name);
        v->setBrand(brand);
        v->setModel(model);
        v->setAvailable(isAvailable);
        v->setMaintenance(needsMaintenance);
        vehicles[vehicleCount++] = v;
    }
    file.close();
}

void addVehicle() {
    if (vehicleCount >= 100) {
        cout << "Storage full!\n";
        return;
    }
    int typeChoice;
    cout << "\n1. Add Car\n2. Add Bike\nChoose type: ";
    cin >> typeChoice;
    Vehicle* v;
    if (typeChoice == 1)
        v = new Car();
    else
        v = new Bike();
    v->inputVehicle();
    vehicles[vehicleCount++] = v;
    saveToFile();
    cout << "Vehicle added!\n";
}

void rentVehicle() {
    int id, days;
    cout << "Enter Vehicle ID to rent: ";
    cin >> id;
    cout << "Enter number of days: ";
    cin >> days;
    for (int i = 0; i < vehicleCount; i++) {
        if (vehicles[i]->getId() == id && vehicles[i]->getAvailable()) {
            float total = vehicles[i]->getPrice() * days;
            vehicles[i]->setAvailable(false);
            saveToFile();
            logRental(id, days, total);
            cout << "Vehicle rented successfully. Total: " << total << endl;
            return;
        }
    }
    cout << "Vehicle not found or unavailable.\n";
}

void viewLogs() {
    ifstream file("rental_logs.txt");
    string line;
    cout << "\n--- Rental Logs ---\n";
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

void markMaintenance() {
    int id;
    cout << "Enter vehicle ID to mark for maintenance: ";
    cin >> id;
    for (int i = 0; i < vehicleCount; i++) {
        if (vehicles[i]->getId() == id) {
            vehicles[i]->setMaintenance(true);
            saveToFile();
            cout << "Vehicle marked for maintenance.\n";
            return;
        }
    }
    cout << "Vehicle not found.\n";
}

int main() {
    if (!login()) return 0;
    loadFromFile();
    int choice;
    while (true) {
        cout << "\nSmart Vehicle Rental System\n";
        cout << "1. Add Vehicle\n2. Rent Vehicle\n3. View Logs\n4. Mark Maintenance\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1)
            addVehicle();
        else if (choice == 2)
            rentVehicle();
        else if (choice == 3)
            viewLogs();
        else if (choice == 4)
            markMaintenance();
        else if (choice == 5)
            break;
        else
            cout << "Invalid option.\n";
    }
    return 0;
}

