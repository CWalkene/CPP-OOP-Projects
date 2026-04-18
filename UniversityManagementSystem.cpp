#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

// Base class
class Person {
protected:
    string name;
    int id;
    string email;
public:
    Person(string n, int i, string e) : name(n), id(i), email(e) {}
    virtual void displayInfo() {
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Email: " << email << endl;
    };
    virtual ~Person() {}
};

// Student class
class Student : virtual public Person {
    string major;
    double gpa;
public:
    Student(string n, int i, string e, string m, double g) : Person(n, i, e), major(m), gpa(g) {}
    void displayInfo() override {
        Person::displayInfo();
        cout << "Major: " << major << endl;
        cout << "GPA: " << gpa << endl;
    }
};

// Employee base class
class Employee : virtual public Person {
protected:
    string position;
    double salary;
public:
    Employee(string n, int i, string e, string p, double s) : Person(n, i, e), position(p), salary(s) {}
    void displayInfo() override {
        Person::displayInfo();
        cout << "Position: " << position << endl;
        cout << "Salary: $" << salary << endl;
    }
};

// Professor class
class Professor : virtual public Employee {
protected:
    string department;
    vector<string> coursesTaught;
public:
    Professor(string n, int i, string e, double sal, string d, vector<string> ct) : Person(n, i, e), Employee(n, i, e, "Professor", sal), department(d), coursesTaught(ct) {}
    void displayInfo() override {
        Employee::displayInfo();
        cout << "Department: " << department << endl;
        cout << "Courses Taught: ";
        for (const string& course : coursesTaught) {
            cout << course << " ";
        }
        cout << endl;
    }
};

// Administrative staff class
class AdministrativeStaff : virtual public Employee {
protected:
    string officeLocation;
    string supervisor;
public:
    AdministrativeStaff(string n, int i, string e, double sal, string o, string s) : Person(n, i, e), Employee(n, i, e, "Administrative Staff", sal), officeLocation(o), supervisor(s) {}
    void displayInfo() override {
        Employee::displayInfo();
        cout << "Office Location: " << officeLocation << endl;
        cout << "Supervisor: " << supervisor << endl;
    }
};

// Dean class (multiple inheritance)
class Dean : public Professor, public AdministrativeStaff {
    double budget;
    string academicVision;
public:
    Dean(string n, int i, string e, double sal, string d, vector<string> ct, string o, string s, double b, string av) 
        : Person(n, i, e), Employee(n, i, e, "Dean", sal), Professor(n, i, e, sal, d, ct), AdministrativeStaff(n, i, e, sal, o, s), budget(b), academicVision(av) {}
    void displayInfo() override {
        Professor::displayInfo();
        cout << "Office Location: " << officeLocation << endl;
        cout << "Supervisor: " << supervisor << endl;
        cout << "Budget: $" << budget << endl;
        cout << "Academic Vision: " << academicVision << endl;
    }
};

// Vice president class
class VicePresident : public Dean {
    string regionalArea;
public:
    VicePresident(string n, int i, string e, double sal, string d, vector<string> ct, string o, string s, double b, string av, string ra) 
        : Person(n, i, e), Employee(n, i, e, "Vice President", sal), Dean(n, i, e, sal, d, ct, o, s, b, av), regionalArea(ra) {}
    void displayInfo() override final {
        Dean::displayInfo();
        cout << "Regional Area: " << regionalArea << endl;
    }
};

// Helper function for integer input validation
int getIntInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        } else {
            cout << "Invalid input. Please enter a valid integer.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Helper function for double input validation
double getDoubleInput(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        } else {
            cout << "Invalid input. Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Main program entry
int main() {
    // Stores all personnel
    vector<Person*> personnel;
    int choice = 0;

    // Main menu loop
    do {
        cout << "\nMenu Options:\n";
        cout << "1. Add Student\n";
        cout << "2. Add Professor\n";
        cout << "3. Add Administrative Staff\n";
        cout << "4. Add Dean\n";
        cout << "5. Add Vice President\n";
        cout << "6. Display All Personnel\n";
        cout << "7. Exit\n";
        choice = getIntInput("Enter your choice: ");

        switch (choice) {
            case 1: {
                // Add a student
                string name, email, major;
                int id;
                double gpa;
                cout << "Enter Name: "; cin >> ws; getline(cin, name);
                id = getIntInput("Enter ID: ");
                cout << "Enter Email: "; cin >> ws; getline(cin, email);
                cout << "Enter Major: "; cin >> ws; getline(cin, major);
                gpa = getDoubleInput("Enter GPA: ");
                personnel.push_back(new Student(name, id, email, major, gpa));
                cout << "Student added successfully.\n";
                break;
            }
            case 2: {
                // Add a professor
                string name, email, dept;
                int id, numCourses;
                double salary;
                vector<string> courses;
                cout << "Enter Name: "; cin >> ws; getline(cin, name);
                id = getIntInput("Enter ID: ");
                cout << "Enter Email: "; cin >> ws; getline(cin, email);
                salary = getDoubleInput("Enter Salary: ");
                cout << "Enter Department: "; cin >> ws; getline(cin, dept);
                numCourses = getIntInput("Enter number of courses taught: ");
                for (int i=0; i<numCourses; i++) {
                    string course;
                    cout << "Course " << (i + 1) << ": "; cin >> ws; getline(cin, course);
                    courses.push_back(course);
                }
                personnel.push_back(new Professor(name, id, email, salary, dept, courses));
                cout << "Professor added successfully.\n";
                break;
            }
            case 3: {
                // Add administrative staff
                string name, email, office, sup;
                int id;
                double salary;
                cout << "Enter Name: "; cin >> ws; getline(cin, name);
                id = getIntInput("Enter ID: ");
                cout << "Enter Email: "; cin >> ws; getline(cin, email);
                salary = getDoubleInput("Enter Salary: ");
                cout << "Enter Office Location: "; cin >> ws; getline(cin, office);
                cout << "Enter Supervisor: "; cin >> ws; getline(cin, sup);
                personnel.push_back(new AdministrativeStaff(name, id, email, salary, office, sup));
                cout << "Administrative Staff added successfully.\n";
                break;
            }
            case 4: {
                // Add a dean
                string name, email, dept, office, sup, vision;
                int id, numCourses;
                double salary, budget;
                vector<string> courses;
                cout << "Enter Name: "; cin >> ws; getline(cin, name);
                id = getIntInput("Enter ID: ");
                cout << "Enter Email: "; cin >> ws; getline(cin, email);
                salary = getDoubleInput("Enter Salary: ");
                cout << "Enter Department: "; cin >> ws; getline(cin, dept);
                cout << "Enter Office Location: "; cin >> ws; getline(cin, office);
                cout << "Enter Supervisor: "; cin >> ws; getline(cin, sup);
                budget = getDoubleInput("Enter Budget: ");
                cout << "Enter Academic Vision: "; cin >> ws; getline(cin, vision);
                numCourses = getIntInput("Enter number of courses taught: ");
                for (int i=0; i<numCourses; i++) {
                    string course;
                    cout << "Course " << (i + 1) << ": "; cin >> ws; getline(cin, course);
                    courses.push_back(course);
                }
                Dean* d = new Dean(name, id, email, salary, dept, courses, office, sup, budget, vision);
                personnel.push_back(d);
                cout << "Dean added successfully.\n";
                break;
            }
            case 5: {
                // Add a vice president
                string name, email, dept, office, sup, vision, region;
                int id, numCourses;
                double salary, budget;
                vector<string> courses;
                cout << "Enter Name: "; cin >> ws; getline(cin, name);
                id = getIntInput("Enter ID: ");
                cout << "Enter Email: "; cin >> ws; getline(cin, email);
                salary = getDoubleInput("Enter Salary: ");
                cout << "Enter Department: "; cin >> ws; getline(cin, dept);
                cout << "Enter Office Location: "; cin >> ws; getline(cin, office);
                cout << "Enter Supervisor: "; cin >> ws; getline(cin, sup);
                budget = getDoubleInput("Enter Budget: ");
                cout << "Enter Academic Vision: "; cin >> ws; getline(cin, vision);
                cout << "Enter Regional Area: "; cin >> ws; getline(cin, region);
                numCourses = getIntInput("Enter number of courses taught: ");
                for (int i=0; i<numCourses; i++) {
                    string course;
                    cout << "Course " << (i + 1) << ": "; cin >> ws; getline(cin, course);
                    courses.push_back(course);
                }
                VicePresident* vp = new VicePresident(name, id, email, salary, dept, courses, office, sup, budget, vision, region);
                personnel.push_back(vp);
                cout << "Vice President added successfully.\n";
                break;
            }
            case 6: {
                // Display info
                cout << "\n--- All Personnel ---\n";
                for (Person* p : personnel) {
                    p->displayInfo();
                    cout << "---------------------\n";
                }
                break;
            }
            case 7: {
                // Exit app
                break;
            }
            default: {
                // Invalid input
                cout << "Invalid choice. Please try again.\n";
                break;
            }
        }
    } while (choice != 7);

    // Free memory
    for (Person* p : personnel) {
        delete p;
    }

    return 0;
}