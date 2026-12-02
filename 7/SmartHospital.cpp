#include <iostream>
using namespace std;

#define SIZE 10

// Structure for patient records
struct Patient
{
    int id;
    string name;
    int age;
    string disease;

    Patient *next;      // Linked List pointer
    Patient *hashNext;  // Hash Table pointer
};

Patient *head = NULL;
Patient *table[SIZE] = {NULL};

// Hash function
int hashFunction(int id)
{
    return id % SIZE;
}

// Register a new patient
void registerPatient()
{
    Patient *p = new Patient;

    cout << "Enter Patient ID: ";
    cin >> p->id;

    // Check if ID already exists
    int index = hashFunction(p->id);
    Patient *temp = table[index];

    while (temp != NULL)
    {
        if (temp->id == p->id)
        {
            cout << "Patient ID already exists!\n";
            delete p;
            return;
        }
        temp = temp->hashNext;
    }

    cout << "Enter Name: ";
    cin >> p->name;

    cout << "Enter Age: ";
    cin >> p->age;

    cout << "Enter Disease: ";
    cin >> p->disease;

    // Insert into Linked List
    p->next = head;
    head = p;

    // Insert into Hash Table using Chaining
    p->hashNext = table[index];
    table[index] = p;

    cout << "Patient registered successfully!\n";
}

// Search patient using Patient ID
void searchPatient()
{
    int id;

    cout << "Enter Patient ID: ";
    cin >> id;

    int index = hashFunction(id);
    Patient *temp = table[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "\nPatient Found!\n";
            cout << "ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Age: " << temp->age << endl;
            cout << "Disease: " << temp->disease << endl;
            return;
        }

        temp = temp->hashNext;
    }

    cout << "Patient not found!\n";
}

// Update patient information
void updatePatient()
{
    int id;

    cout << "Enter Patient ID: ";
    cin >> id;

    int index = hashFunction(id);
    Patient *temp = table[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "Enter New Name: ";
            cin >> temp->name;

            cout << "Enter New Age: ";
            cin >> temp->age;

            cout << "Enter New Disease: ";
            cin >> temp->disease;

            cout << "Patient information updated!\n";
            return;
        }

        temp = temp->hashNext;
    }

    cout << "Patient not found!\n";
}

// Discharge patient
void dischargePatient()
{
    int id;

    cout << "Enter Patient ID: ";
    cin >> id;

    int index = hashFunction(id);

    // Delete from Linked List
    Patient *temp = head;
    Patient *prev = NULL;

    while (temp != NULL && temp->id != id)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        cout << "Patient not found!\n";
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    // Delete from Hash Table
    Patient *current = table[index];
    Patient *previous = NULL;

    while (current != NULL && current->id != id)
    {
        previous = current;
        current = current->hashNext;
    }

    if (previous == NULL)
        table[index] = current->hashNext;
    else
        previous->hashNext = current->hashNext;

    delete temp;

    cout << "Patient discharged successfully!\n";
}

// Display all patient records
void displayPatients()
{
    Patient *temp = head;

    if (temp == NULL)
    {
        cout << "No patient records available!\n";
        return;
    }

    cout << "\n--- All Patient Records ---\n";

    while (temp != NULL)
    {
        cout << "\nID: " << temp->id;
        cout << "\nName: " << temp->name;
        cout << "\nAge: " << temp->age;
        cout << "\nDisease: " << temp->disease << endl;

        temp = temp->next;
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== SMART HOSPITAL SYSTEM =====\n";
        cout << "1. Register Patient\n";
        cout << "2. Search Patient\n";
        cout << "3. Update Patient\n";
        cout << "4. Discharge Patient\n";
        cout << "5. Display All Patients\n";
        cout << "6. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                registerPatient();
                break;

            case 2:
                searchPatient();
                break;

            case 3:
                updatePatient();
                break;

            case 4:
                dischargePatient();
                break;

            case 5:
                displayPatients();
                break;

            case 6:
                cout << "Exiting System...\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
