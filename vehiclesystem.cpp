#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "VehicleSystem.h"

using namespace std;

// === User Implementation ===
User::User() : name(""), email(""), phone("") {}
User::User(string nm, string em, string ph) : name(nm), email(em), phone(ph) {}
User::~User() {}
string User::getName() const { return name; }
string User::getEmail() const { return email; }
string User::getPhone() const { return phone; }

// === VehicleOwner Implementation ===
VehicleOwner::VehicleOwner() : User() {}
VehicleOwner::VehicleOwner(string nm, string em, string ph) : User(nm, em, ph) {}

// === Vehicle Implementation ===
Vehicle::Vehicle() : plateNumber(""), vehicleType(""), year(0), owner() {}
Vehicle::Vehicle(string plate, string type, int yr, VehicleOwner own) 
    : plateNumber(plate), vehicleType(type), year(yr), owner(own) {}

string Vehicle::getPlateNumber() const { return plateNumber; }
string Vehicle::getVehicleType() const { return vehicleType; }
int Vehicle::getYear() const { return year; }
VehicleOwner Vehicle::getOwner() const { return owner; }

// === Validation Functions ===
bool validateEmail(const string& email) {
    if (email.empty() || email.front() == '@' || email.back() == '.' || email.front() == '.' || email.back() == '@') 
        return false;
    size_t atPos = email.find('@');
    size_t dotPos = email.find('.', atPos);
    return (atPos != string::npos && dotPos != string::npos);
}

bool validatePhone(const string& phone) {
    if (phone.length() != 13) return false;
    if (phone.substr(0, 4) != "+250") return false;
    for (size_t i = 4; i < phone.length(); i++) {
        if (!isdigit(phone[i])) return false;
    }
    return true;
}

bool validatePlate(const string& plate) {
    if (plate.length() < 5 || plate.length() > 8) return false;
    return true;
}

// === Core Functions ===
void addVehicleRecord() {
    string plate, type, name, email, phone;
    int year;

    cout << "\n--- Add New Vehicle & Owner Record ---" << endl;
    
    do {
        cout << "Enter Plate Number (e.g., RAA123A): ";
        cin >> plate;
        if (!validatePlate(plate)) cout << "Invalid format! Try again." << endl;
    } while (!validatePlate(plate));

    cout << "Enter Vehicle Type (e.g., Sedan, SUV): ";
    cin.ignore();
    getline(cin, type);

    cout << "Enter Year: ";
    while (!(cin >> year) || year < 1886 || year > 2026) {
        cout << "Invalid Year! Enter a valid year: ";
        cin.clear();
        cin.ignore(123, '\n');
    }

    cout << "Enter Owner Name: ";
    cin.ignore();
    getline(cin, name);

    do {
        cout << "Enter Owner Email: ";
        cin >> email;
        if (!validateEmail(email)) cout << "Invalid Email! Must contain '@' and '.'." << endl;
    } while (!validateEmail(email));

    do {
        cout << "Enter Owner Phone (e.g., +250788123456): ";
        cin >> phone;
        if (!validatePhone(phone)) cout << "Invalid Phone! Must start with +250 and be exactly 13 characters." << endl;
    } while (!validatePhone(phone));

    ofstream file("records.txt", ios::app);
    if (!file) {
        cout << "Error opening file!" << endl;
        return;
    }

    file << plate << "," << type << "," << year << "," << name << "," << email << "," << phone << endl;
    file.close();
    cout << "Record saved successfully to records.txt!" << endl;
}

void displayAllRecords() {
    ifstream file("records.txt");
    if (!file) {
        cout << "No records found. Please add a record first." << endl;
        return;
    }

    string line;
    cout << "\n" << setfill('=') << setw(105) << "=" << setfill(' ') << endl;
    cout << left << setw(15) << "Plate No" << setw(15) << "Type" << setw(10) << "Year" 
         << setw(20) << "Owner Name" << setw(25) << "Email" << setw(20) << "Phone" << endl;
    cout << setfill('-') << setw(105) << "-" << setfill(' ') << endl;

    while (getline(file, line)) {
        stringstream ss(line);
        string plate, type, yearStr, name, email, phone;

        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, yearStr, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        if (!plate.empty()) {
            cout << left << setw(15) << plate << setw(15) << type << setw(10) << yearStr 
                 << setw(20) << name << setw(25) << email << setw(20) << phone << endl;
        }
    }
    cout << setfill('=') << setw(105) << "=" << setfill(' ') << endl;
    file.close();
}

void searchVehicle() {
    ifstream file("records.txt");
    if (!file) {
        cout << "No records found in the system." << endl;
        return;
    }

    string searchPlate;
    cout << "\nEnter Plate Number to search: ";
    cin >> searchPlate;

    string line;
    bool found = false;
    while (getline(file, line)) {
        stringstream ss(line);
        string plate, type, yearStr, name, email, phone;

        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, yearStr, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        if (plate == searchPlate) {
            found = true;
            cout << "\n--- Vehicle Record Found ---" << endl;
            cout << "Plate Number: " << plate << endl;
            cout << "Vehicle Type: " << type << endl;
            cout << "Manufacture Year: " << yearStr << endl;
            cout << "Owner Name: " << name << endl;
            cout << "Owner Email: " << email << endl;
            cout << "Owner Phone: " << phone << endl;
            break;
        }
    }
    file.close();
    if (!found) {
        cout << "Vehicle with plate number '" << searchPlate << "' does not exist." << endl;
    }
}