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

    void addMember(int prn, const string& name, char role) {
        Student* newStudent = new Student(prn, name);

        if (head == nullptr) {
            head = newStudent;
            tail = newStudent;
            cout << name << " (" << prn << ") added as the first member (President/Secretary)." << endl;
            return;
        }

        if (role == 'P' || role == 'p') {
            newStudent->next = head;
            head = newStudent;
            cout << name << " (" << prn << ") added as President." << endl;
        } else if (role == 'S' || role == 's') {
            tail->next = newStudent;
            tail = newStudent;
            cout << name << " (" << prn << ") added as Secretary." << endl;
        } else {
            if (head == tail) {
                head->next = newStudent;
                newStudent->next = tail;
            } else {
                Student* current = head;
                while (current->next != tail && current->next != nullptr) {
                    current = current->next;
                }
                newStudent->next = tail;
                current->next = newStudent;
            }
            cout << name << " (" << prn << ") added as a regular member." << endl;
        }
    }

    void deleteMember(int prn) {
        if (head == nullptr) {
            cout << "Club is empty. Cannot delete." << endl;
            return;
        }

        if (head->prn == prn) {
            Student* temp = head;
            if (head == tail) { 
                head = nullptr;
                tail = nullptr;
            } else {
                head = head->next;
            }
            cout << "Member " << temp->name << " (PRN: " << temp->prn << ") deleted (President)." << endl;
            delete temp;
            return;
        }

        Student* current = head;
        Student* prev = nullptr;

        while (current != nullptr && current->prn != prn) {
            prev = current;
            current = current->next;
        }

        if (current == nullptr) {
            cout << "Member with PRN " << prn << " not found." << endl;
            return;
        }

        if (current == tail) {
            if (prev != nullptr) {
                prev->next = nullptr;
                tail = prev;
            } else { 
                head = nullptr;
                tail = nullptr;
            }
            cout << "Member " << current->name << " (PRN: " << current->prn << ") deleted (Secretary)." << endl;
            delete current;
            return;
        }

        prev->next = current->next;
        cout << "Member " << current->name << " (PRN: " << current->prn << ") deleted." << endl;
        delete current;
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

    void concatenateLists(PinnacleClub& otherClub) {
        if (otherClub.head == nullptr) {
            cout << "Second club (division) is empty. No concatenation needed." << endl;
            return;
        }
        if (this->head == nullptr) {
            this->head = otherClub.head;
            this->tail = otherClub.tail;
            cout << "First club was empty. Second club's members are now in the first club." << endl;
        } else {
            this->tail->next = otherClub.head; 
            this->tail = otherClub.tail;      
            cout << "Two club divisions concatenated successfully." << endl;
        }
       
        otherClub.head = nullptr;
        otherClub.tail = nullptr;
    }
};

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    PinnacleClub divisionA;
    PinnacleClub divisionB;
    PinnacleClub* currentClub = &divisionA; 

    int choice;
    int prn;
    string name;
    int clubChoice;
    char roleChoice;

    do {
        cout << "\n=============================================" << endl;
        cout << "Currently Managing Club: " << (currentClub == &divisionA ? "Division A" : "Division B") << endl;
        cout << "=============================================" << endl;
        cout << "1. Add Member (President/Secretary/Regular)" << endl;
        cout << "2. Delete Member (by PRN)" << endl;
        cout << "3. Display Members" << endl;
        cout << "4. Count Members" << endl;
        cout << "5. Concatenate Divisions" << endl;
        cout << "6. Switch Division (A/B)" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter your choice: ";
        
        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            clearInputBuffer();
        }
        clearInputBuffer();


        switch (choice) {
            case 1: {
                cout << "Enter PRN: ";
                while (!(cin >> prn)) {
                    cout << "Invalid PRN. Enter a number: "; cin.clear(); clearInputBuffer();
                }
                clearInputBuffer();
                cout << "Enter Name: ";
                getline(cin, name);
                cout << "Add as (P)resident, (S)ecretary, or (R)egular member? (P/S/R): ";
                cin >> roleChoice;
                clearInputBuffer();

                currentClub->addMember(prn, name, roleChoice);
                break;
            }
            case 2: {
                cout << "Enter PRN of member to delete: ";
                 while (!(cin >> prn)) {
                    cout << "Invalid PRN. Enter a number: "; cin.clear(); clearInputBuffer();
                }
                clearInputBuffer();
                currentClub->deleteMember(prn);
                break;
            }
            case 3: {
                currentClub->displayMembers();
                break;
            }
            case 4: {
                cout << "Total members in this division: " << currentClub->countMembers() << endl;
                break;
            }
            case 5: {
                if (currentClub == &divisionA) {
                    cout << "Concatenating Division B into Division A." << endl;
                    divisionA.concatenateLists(divisionB);
                } else {
                    cout << "Concatenating Division A into Division B." << endl;
                    divisionB.concatenateLists(divisionA);
                }
                cout << "Active division is now the combined list." << endl;
                currentClub->displayMembers();
                break;
            }
            case 6: {
                 if (currentClub == &divisionA) {
                    currentClub = &divisionB;
                    cout << "Switched to Division B." << endl;
                } else {
                    currentClub = &divisionA;
                    cout << "Switched to Division A." << endl;
                }
                break;
            }
            case 7: 
                cout << "Exiting Pinnacle Club Management System. Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 7);

    return 0;
}