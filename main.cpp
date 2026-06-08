#include <iostream>
#include "VehicleSystem.h"

using namespace std;

int main() {
    int choice;
    while (true) {
        cout << "\n===== Vehicle Registration & Owner Management =====" << endl;
        cout << "1. Add Vehicle Record" << endl;
        cout << "2. Display All Records" << endl;
        cout << "3. Search Vehicle by Plate" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter choice (1-4): ";
        cin >> choice;

        switch (choice) {
            case 1:
                addVehicleRecord();
                break;
            case 2:
                displayAllRecords();
                break;
            case 3:
                searchVehicle();
                break;
            case 4:
                cout << "Exiting system..." << endl;
                return 0;
            default:
                cout << "Invalid choice! Try again." << endl;
        }
    }
    return 0;
}