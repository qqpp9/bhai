#include <iostream>
#include <string>
#include <limits>

using namespace std;

struct Student {
    int prn;
    string name;
    Student* next;

    Student(int p, const string& n) : prn(p), name(n), next(nullptr) {}
};

class PinnacleClub {
private:
    Student* head; 
    Student* tail; 
public:
    PinnacleClub() : head(nullptr), tail(nullptr) {}

    ~PinnacleClub() {
        Student* current = head;
        while (current != nullptr) {
            Student* next = current->next;
            delete current;
            current = next;
        }
    }

    void addMember(int prn, const string& name) {
        Student* newStudent = new Student(prn, name);

        if (head == nullptr) {
            cout << "No president or secretary exists." << endl;
            cout << "Adding " << name << " as the first member (President)." << endl;
            head = newStudent;
            tail = newStudent;
            return;
        }

        if (head == tail) {
            head->next = newStudent;
            newStudent->next = tail; 
            cout << name << " (" << prn << ") added as a regular member." << endl;
        } else {
            Student* current = head;
            while (current->next != tail && current->next != nullptr) {
                current = current->next;
            }
            
            if (current->next == tail) {
                newStudent->next = tail;
                current->next = newStudent;
                cout << name << " (" << prn << ") added as a regular member." << endl;
            } else {
                current->next = newStudent;
                tail = newStudent;
                cout << name << " (" << prn << ") added (list was in unexpected state, added to end)." << endl;
            }
        }
    }

    void addPresident(int prn, const string& name) {
        Student* newStudent = new Student(prn, name);
        if (head == nullptr) {
            head = newStudent;
            tail = newStudent;
            cout << name << " (" << prn << ") added as President (and Secretary)." << endl;
        } else {
            newStudent->next = head;
            head = newStudent;
            cout << name << " (" << prn << ") added as President." << endl;
        }
    }

    void addSecretary(int prn, const string& name) {
        Student* newStudent = new Student(prn, name);
        if (head == nullptr) {
            head = newStudent;
            tail = newStudent;
            cout << name << " (" << prn << ") added as Secretary (and President)." << endl;
        } else {
            tail->next = newStudent;
            tail = newStudent;
            cout << name << " (" << prn << ") added as Secretary." << endl;
        }
    }

    int countMembers() const {
        int count = 0;
        Student* current = head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }

    void displayMembers() const {
        if (head == nullptr) {
            cout << "Club has no members." << endl;
            return;
        }
        Student* current = head;
        cout << "\n--- Pinnacle Club Members ---" << endl;
        while (current != nullptr) {
            cout << "PRN: " << current->prn << ", Name: " << current->name;
            if (current == head) {
                cout << " (President)";
            } else if (current == tail) {
                cout << " (Secretary)";
            }
            cout << endl;
            current = current->next;
        }
        cout << "---------------------------\n" << endl;
    }
};

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    PinnacleClub club;
    int choice;
    int prn;
    string name;

    do {
        cout << "\n--- Pinnacle Club Management System ---" << endl;
        cout << "1. Add Member" << endl;
        cout << "2. Add President" << endl;
        cout << "3. Add Secretary" << endl;
        cout << "4. Count Total Members" << endl;
        cout << "5. Display All Members" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";

        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            clearInputBuffer();
        }
        clearInputBuffer();

        switch (choice) {
            case 1: {
                cout << "Enter PRN for new member: ";
                while (!(cin >> prn)) {
                    cout << "Invalid PRN. Enter a number: ";
                    cin.clear();
                    clearInputBuffer();
                }
                clearInputBuffer();
                cout << "Enter Name for new member: ";
                getline(cin, name);
                club.addMember(prn, name);
                break;
            }
            case 2: {
                cout << "Enter PRN for new President: ";
                while (!(cin >> prn)) {
                    cout << "Invalid PRN. Enter a number: ";
                    cin.clear();
                    clearInputBuffer();
                }
                clearInputBuffer();
                cout << "Enter Name for new President: ";
                getline(cin, name);
                club.addPresident(prn, name);
                break;
            }
            case 3: {
                cout << "Enter PRN for new Secretary: ";
                 while (!(cin >> prn)) {
                    cout << "Invalid PRN. Enter a number: ";
                    cin.clear();
                    clearInputBuffer();
                }
                clearInputBuffer();
                cout << "Enter Name for new Secretary: ";
                getline(cin, name);
                club.addSecretary(prn, name);
                break;
            }
            case 4: {
                cout << "Total members in the club: " << club.countMembers() << endl;
                break;
            }
            case 5: {
                club.displayMembers();
                break;
            }
            case 6:
                cout << "Exiting system. Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
    } while (choice != 6);

    return 0;
}
