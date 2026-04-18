#include <iostream>
#include <cstring>
using namespace std;

struct Date {
    int day;
    int month;
    int year;
};

struct Location {
    char city[50];
    char country[50];
};

struct Package {
    char description[100];
    double weight;
    double value;
};

struct ShipStatus {
    char status[20];
    Date UpdateDate;
    Location location;
};

struct Shipment {
    int ID;
    int packageCount;
    Package* packages;
    Location srcLocation;
    Location destLocation;
    ShipStatus* statusUpdates;
    int statusUpdateCount;
    Date shipmentDate;
};

// ID validation
int getValidID() {
    int id;
    while (!(cin >> id) || id < 1000 || id > 9999) {
        cout << "Invalid ID. Please enter a 4-digit ID: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    return id;
}

// Date validation
bool isValidDate(int d, int m, int y) {
    if (y < 1900 || y > 2100) return false;
    if (m < 1 || m > 12) return false;
    if (d < 1) return false;
    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0))) {
        return d <= 29;
    }
    return d <= daysInMonth[m - 1];
}

// Add new shipment
void addShip(Shipment*& ships, int& totalShipments) {
    int count;
    cout << "Enter the number of shipments: ";
    cin >> count;
    
    // Dynamically allocate memory for new array
    Shipment* tempShips = new Shipment[totalShipments + count];
    if (ships != nullptr) {
        for (int i = 0; i < totalShipments; i++) {
            *(tempShips + i) = *(ships + i);
        }
        delete[] ships; 
    }
    ships = tempShips;
    
    for(int i = totalShipments; i < totalShipments + count; i++) {
        Shipment* curShip = (ships + i);
        
        cout << "Entering Ship " << i+1 << ": \n";
        cout << "Enter 4-digit ID: "; curShip->ID = getValidID();
        cout << "Enter package count: "; cin >> curShip->packageCount;
        
        // Dynamically allocate packages array
        curShip->packages = new Package[curShip->packageCount];
        
        for(int j = 0; j < curShip->packageCount; j++) {
            Package* curPkg = (curShip->packages + j);
            cout << "Entering Package " << j+1 << ": \n";
            cout << "   Enter description: ";
            cin.ignore(); cin.getline(curPkg->description, 100);
            cout << "   Enter weight: "; cin >> curPkg->weight;
            cout << "   Enter value: "; cin >> curPkg->value;
        }
        
        cout << "Enter source city: ";
        cin.ignore(); cin.getline(curShip->srcLocation.city, 50);
        cout << "Enter source country: ";
        cin.getline(curShip->srcLocation.country, 50);
        
        cout << "Enter destination city: ";
        cin.getline(curShip->destLocation.city, 50);
        cout << "Enter destination country: ";
        cin.getline(curShip->destLocation.country, 50);
        
        curShip->statusUpdateCount = 1;
        // Dynamically allocate status updates array
        curShip->statusUpdates = new ShipStatus[1];
        cout << "Enter initial status: ";
        cin.getline(curShip->statusUpdates[0].status, 20);
        do {
            cout << "Enter shipment day: ";
            cin >> curShip->shipmentDate.day;
            cout << "Enter shipment month: ";
            cin >> curShip->shipmentDate.month;
            cout << "Enter shipment year: ";
            cin >> curShip->shipmentDate.year;
            if (!isValidDate(curShip->shipmentDate.day, curShip->shipmentDate.month, curShip->shipmentDate.year)) {
                cout << "Invalid date. Please try again.\n";
            }
        } while (!isValidDate(curShip->shipmentDate.day, curShip->shipmentDate.month, curShip->shipmentDate.year));
    }
    totalShipments += count;
}

// Add package to existing shipment
void addPackage(Shipment* ships, int totalShipments) {
    int shipID;
    cout << "Enter Shipment ID: ";
    shipID = getValidID();
    
    Shipment* targetShip = nullptr;
    for(int k = 0; k < totalShipments; k++) {
        if((ships + k)->ID == shipID) {
            targetShip = (ships + k);
            break;
        }
    }
    
    if(targetShip == nullptr) {
        cout << "Shipment not found!\n";
        return;
    }
    
    int numPackages;
    cout << "Enter number of packages to add: ";
    cin >> numPackages;
    
    Package* tempPackages = new Package[targetShip->packageCount + numPackages];
    for(int j = 0; j < targetShip->packageCount; j++) {
        *(tempPackages + j) = *(targetShip->packages + j);
    }
    delete[] targetShip->packages;
    targetShip->packages = tempPackages;
    
    for(int j = targetShip->packageCount; j < targetShip->packageCount + numPackages; j++) {
        Package* curPkg = (targetShip->packages + j);
        cout << "Entering Package " << j+1 << ": \n";
        cout << "   Enter description: ";
        cin.ignore(); cin.getline(curPkg->description, 100);
        cout << "   Enter weight: ";
        cin >> curPkg->weight;
        cout << "   Enter value: ";
        cin >> curPkg->value;
    }
    
    targetShip->packageCount += numPackages;
    cout << "Packages added successfully!\n";
}

// Add status update
void addStatusUpdate(Shipment* ships, int totalShipments) {
    int shipID;
    cout << "Enter Shipment ID: ";
    shipID = getValidID();
    
    Shipment* targetShip = nullptr;
    for(int k = 0; k < totalShipments; k++) {
        if((ships + k)->ID == shipID) {
            targetShip = (ships + k);
            break;
        }
    }
    
    if(targetShip == nullptr) {
        cout << "Shipment not found!\n";
        return;
    }
    
    ShipStatus* tempUpdates = new ShipStatus[targetShip->statusUpdateCount + 1];
    for(int j = 0; j < targetShip->statusUpdateCount; j++) {
        *(tempUpdates + j) = *(targetShip->statusUpdates + j);
    }
    delete[] targetShip->statusUpdates;
    targetShip->statusUpdates = tempUpdates;
    
    int j = targetShip->statusUpdateCount;
    ShipStatus* curStatus = (targetShip->statusUpdates + j);
    
    cout << "Enter status: ";
    cin.ignore(); cin.getline(curStatus->status, 20);
    do {
        cout << "Enter update day: ";
        cin >> curStatus->UpdateDate.day;
        cout << "Enter update month: ";
        cin >> curStatus->UpdateDate.month;
        cout << "Enter update year: ";
        cin >> curStatus->UpdateDate.year;
        if (!isValidDate(curStatus->UpdateDate.day, curStatus->UpdateDate.month, curStatus->UpdateDate.year)) {
            cout << "Invalid date. Please try again.\n";
        }
    } while (!isValidDate(curStatus->UpdateDate.day, curStatus->UpdateDate.month, curStatus->UpdateDate.year));
    cout << "Enter city: ";
    cin.ignore(); cin.getline(curStatus->location.city, 50);
    cout << "Enter country: ";
    cin.getline(curStatus->location.country, 50);
    
    targetShip->statusUpdateCount++;
    cout << "Status update added successfully!\n";
}

// Display all records
void displayAllShip(const Shipment* ships, int totalShipments) {
    if(totalShipments == 0) {
        cout << "No shipments available!\n";
        return;
    }
    
    for(int i = 0; i < totalShipments; i++) {
        const Shipment* curShip = (ships + i);
        cout << "\n--- Shipment " << i+1 << " ---\n";
        cout << "ID: " << curShip->ID << "\n";
        cout << "Source: " << curShip->srcLocation.city << ", " << curShip->srcLocation.country << "\n";
        cout << "Destination: " << curShip->destLocation.city << ", " << curShip->destLocation.country << "\n";
        cout << "Shipment Date: " << curShip->shipmentDate.day << "/" << curShip->shipmentDate.month << "/" << curShip->shipmentDate.year << "\n";
        cout << "Packages: " << curShip->packageCount << "\n";
        
        for(int j = 0; j < curShip->packageCount; j++) {
            const Package* curPkg = (curShip->packages + j);
            cout << "  Package " << j+1 << ": " << curPkg->description << " (Weight: " << curPkg->weight << "kg, Value: $" << curPkg->value << ")\n";
        }
        
        cout << "Status Updates: " << curShip->statusUpdateCount << "\n";
        for(int j = 0; j < curShip->statusUpdateCount; j++) {
            const ShipStatus* curStatus = (curShip->statusUpdates + j);
            cout << "  " << curStatus->status << " - " << curStatus->UpdateDate.day << "/" << curStatus->UpdateDate.month << "/" << curStatus->UpdateDate.year << " at " << curStatus->location.city << "\n";
        }
    }
}

// Search records
void searchShip(const Shipment* ships, int totalShipments) {
    cout << "Search by: 1. ID  2. Destination City\n";
    int choice;
    cin >> choice;
    
    if(choice == 1) {
        int searchID;
        cout << "Enter Shipment ID: ";
        cin >> searchID;
        
        for(int i = 0; i < totalShipments; i++) {
            const Shipment* curShip = (ships + i);
            if(curShip->ID == searchID) {
                cout << "\n--- Shipment Found ---\n";
                cout << "ID: " << curShip->ID << "\n";
                cout << "Source: " << curShip->srcLocation.city << ", " << curShip->srcLocation.country << "\n";
                cout << "Destination: " << curShip->destLocation.city << ", " << curShip->destLocation.country << "\n";
                cout << "Packages: " << curShip->packageCount << "\n";
                return;
            }
        }
        cout << "Shipment not found!\n";
    }
    else if(choice == 2) {
        char searchCity[50];
        cout << "Enter Destination City: ";
        cin.ignore();
        cin.getline(searchCity, 50);
        
        bool found = false;
        for(int i = 0; i < totalShipments; i++) {
            const Shipment* curShip = (ships + i);
            if(strcmp(curShip->destLocation.city, searchCity) == 0) {
                cout << "\n--- Shipment Found ---\n";
                cout << "ID: " << curShip->ID << "\n";
                cout << "Source: " << curShip->srcLocation.city << ", " << curShip->srcLocation.country << "\n";
                cout << "Destination: " << curShip->destLocation.city << ", " << curShip->destLocation.country << "\n";
                cout << "Packages: " << curShip->packageCount << "\n";
                found = true;
            }
        }
        if(!found) cout << "No shipments found for this city!\n";
    }
}

// Free all dynamically allocated memory to prevent leaks
void freeMemory(Shipment* ships, int totalShipments) {
    if (ships != nullptr) {
        for (int i = 0; i < totalShipments; i++) {
            delete[] (ships + i)->packages; 
            delete[] (ships + i)->statusUpdates;
        }
        delete[] ships; 
    }
}

// Main menu display
int menu() {
    cout << "\n===== Shipment Tracking System =====\n";
    cout << "Enter the number of the operation you want to perform:\n";
    cout << "1. Add Shipment\n";
    cout << "2. Add Package\n";
    cout << "3. Add Status Update\n";
    cout << "4. Display All Shipments\n";
    cout << "5. Search for Shipment Details\n";
    cout << "0. Exit\n\n";
    cout << "Choice: ";
    
    int choice = 0;
    cin >> choice;
    return choice;
}

int main() {
    Shipment* ships = nullptr;
    int totalShipments = 0;
    int choice;
    
    do {
        choice = menu();
        switch (choice) {
            case 1: addShip(ships, totalShipments); break;
            case 2: addPackage(ships, totalShipments); break;
            case 3: addStatusUpdate(ships, totalShipments); break;
            case 4: displayAllShip(ships, totalShipments); break;
            case 5: searchShip(ships, totalShipments); break;
            case 0: 
                cout << "Exiting...\n";
                freeMemory(ships, totalShipments); 
                break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 0);
    
    return 0;
}