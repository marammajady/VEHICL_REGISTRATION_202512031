#ifndef VEHICLESYSTEM_H
#define VEHICLESYSTEM_H

#include <string>
using namespace std;

// Base Class
class User {
protected:
    string name;
    string email;
    string phone;

public:
    User();
    User(string nm, string em, string ph);
    virtual ~User();

    // Getters
    string getName() const;
    string getEmail() const;
    string getPhone() const;
};

// Derived Class
class VehicleOwner : public User {
public:
    VehicleOwner();
    VehicleOwner(string nm, string em, string ph); // Constructor chaining
};

// Separate Vehicle Class
class Vehicle {
private:
    string plateNumber;
    string vehicleType;
    int year;
    VehicleOwner owner; // Logical relationship

public:
    Vehicle();
    Vehicle(string plate, string type, int yr, VehicleOwner own);

    string getPlateNumber() const;
    string getVehicleType() const;
    int getYear() const;
    VehicleOwner getOwner() const;
};

// Core System Functions
void addVehicleRecord();
void displayAllRecords();
void searchVehicle();

// Input Validation Functions
bool validateEmail(const string& email);
bool validatePhone(const string& phone);
bool validatePlate(const string& plate);

#endif