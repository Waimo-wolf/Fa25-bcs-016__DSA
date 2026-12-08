
#include <iostream>
#include <string>
using namespace std;

// Structure to store patient information
struct Patient
{
    int patientID;
    string name;
    int age;
    string condition;
    int priority;
};

// Priority Queue using an array
class Hospital
{
private:
    Patient patients[100];
    int size;

public:

    // Constructor
    Hospital()
    {
        size = 0;
    }

    // Register a new patient
    void registerPatient()
    {
        if (size == 100)
        {
            cout << "\nHospital registration is full!\n";
            return;
        }

        Patient p;

        cout << "\nEnter Patient ID: ";
        cin >> p.patientID;

        cin.ignore();

        cout << "Enter Patient Name: ";
        getline(cin, p.name);

        cout << "Enter Patient Age: ";
        cin >> p.age;

        int choice;

        cout << "\nSelect Patient Condition:\n";
        cout << "1. Emergency\n";
        cout << "2. Serious\n";
        cout << "3. Normal\n";
        cout << "Enter choice: ";
        cin >> choice;

        // Assign priority according to condition
        if (choice == 1)
        {
            p.condition = "Emergency";
            p.priority = 3;
        }
        else if (choice == 2)
        {
            p.condition = "Serious";
            p.priority = 2;
        }
        else if (choice == 3)
        {
            p.condition = "Normal";
            p.priority = 1;
        }
        else
        {
            cout << "\nInvalid condition!\n";
            return;
        }

        // Insert patient according to priority
        int i = size - 1;

        while (i >= 0 && patients[i].priority < p.priority)
        {
            patients[i + 1] = patients[i];
            i--;
        }

        patients[i + 1] = p;
        size++;

        cout << "\nPatient registered successfully!\n";
    }

    // Serve the highest-priority patient
    void servePatient()
    {
        if (size == 0)
        {
            cout << "\nNo patients available!\n";
            return;
        }

        cout << "\nPatient being served:\n";
        cout << "Patient ID: " << patients[0].patientID << endl;
        cout << "Name: " << patients[0].name << endl;
        cout << "Age: " << patients[0].age << endl;
        cout << "Condition: " << patients[0].condition << endl;

        // Remove the served patient
        for (int i = 0; i < size - 1; i++)
        {
            patients[i] = patients[i + 1];
        }

        size--;

        cout << "\nPatient served successfully!\n";
    }

    // Display all registered patients
    void displayPatients()
    {
        if (size == 0)
        {
            cout << "\nNo patients registered!\n";
            return;
        }

        cout << "\n===== Patient Waiting List =====\n";

        for (int i = 0; i < size; i++)
        {
            cout << "\nPatient ID: " << patients[i].patientID;
            cout << "\nName: " << patients[i].name;
            cout << "\nAge: " << patients[i].age;
            cout << "\nCondition: " << patients[i].condition;
            cout << "\nPriority: " << patients[i].priority;
            cout << "\n-----------------------------\n";
        }
    }
};

// Main function
int main()
{
    Hospital h;
    int choice;

    do
    {
        cout << "\n===== Hospital Registration System =====\n";
        cout << "1. Register Patient\n";
        cout << "2. Serve Patient\n";
        cout << "3. Display Patients\n";
        cout << "4. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                h.registerPatient();
                break;

            case 2:
                h.servePatient();
                break;

            case 3:
                h.displayPatients();
                break;

            case 4:
                cout << "\nExiting Hospital System...\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 4);

    return 0;
}
