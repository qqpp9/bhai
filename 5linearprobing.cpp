#include <iostream>
#include <string>
#include <vector>
#include <limits>

using namespace std;

const int TABLE_SIZE = 10;

struct Client {
    long long phoneNumber;
    string name;
};

struct HashEntry {
    Client client;
    int status; // 0 = EMPTY, 1 = OCCUPIED, 2 = DELETED
};

class HashTable {
private:
    HashEntry table[TABLE_SIZE];

    int hashFunction(long long key) {
        return key % TABLE_SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            table[i].status = 0;
            table[i].client.phoneNumber = -1;
            table[i].client.name = "";
        }
    }

    void insert(Client newClient) {
        int index = hashFunction(newClient.phoneNumber);
        int originalIndex = index;
        int i = 0;

        do {
            if (table[index].status == 0 || table[index].status == 2) {
                table[index].client = newClient;
                table[index].status = 1;
                cout << "Client '" << newClient.name << "' inserted at index " << index << endl;
                return;
            }

            if (table[index].status == 1 && table[index].client.phoneNumber == newClient.phoneNumber) {
                cout << "Phone number " << newClient.phoneNumber << " already exists. Updating name." << endl;
                table[index].client.name = newClient.name;
                return;
            }
            
            i++;
            index = (originalIndex + i) % TABLE_SIZE;

        } while (index != originalIndex);

        cout << "Error: Hash table is full. Could not insert '" << newClient.name << "'." << endl;
    }

    string search(long long phoneNumber) {
        int index = hashFunction(phoneNumber);
        int originalIndex = index;
        int i = 0;

        do {
            if (table[index].status == 0) {
                return "NOT FOUND";
            }

            if (table[index].status == 1 && table[index].client.phoneNumber == phoneNumber) {
                return table[index].client.name;
            }

            i++;
            index = (originalIndex + i) % TABLE_SIZE;

        } while (table[index].status != 0 && index != originalIndex);

        return "NOT FOUND";
    }

    void remove(long long phoneNumber) {
        int index = hashFunction(phoneNumber);
        int originalIndex = index;
        int i = 0;

        do {
            if (table[index].status == 0) {
                cout << "Client with phone " << phoneNumber << " not found." << endl;
                return;
            }

            if (table[index].status == 1 && table[index].client.phoneNumber == phoneNumber) {
                table[index].status = 2; // Mark as DELETED
                cout << "Client '" << table[index].client.name << "' removed." << endl;
                table[index].client.phoneNumber = -1;
                table[index].client.name = "";
                return;
            }

            i++;
            index = (originalIndex + i) % TABLE_SIZE;

        } while (table[index].status != 0 && index != originalIndex);

        cout << "Client with phone " << phoneNumber << " not found." << endl;
    }

    void display() {
        cout << "\n--- Telephone Book (Hash Table) ---" << endl;
        for (int i = 0; i < TABLE_SIZE; ++i) {
            cout << "Index " << i << ": ";
            if (table[i].status == 1) {
                cout << "Name: " << table[i].client.name 
                     << ", Phone: " << table[i].client.phoneNumber << endl;
            } else if (table[i].status == 2) {
                cout << "[DELETED]" << endl;
            } else {
                cout << "[EMPTY]" << endl;
            }
        }
        cout << "-------------------------------------" << endl;
    }
};

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    HashTable phoneBook;
    int choice;
    string name;
    long long phone;

    do {
        cout << "\n--- Client Database Menu ---" << endl;
        cout << "1. Insert Client" << endl;
        cout << "2. Search by Phone Number" << endl;
        cout << "3. Delete by Phone Number" << endl;
        cout << "4. Display Table" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";

        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            clearInputBuffer();
        }
        clearInputBuffer();

        switch (choice) {
            case 1: {
                Client newClient;
                cout << "Enter client name: ";
                getline(cin, newClient.name);
                cout << "Enter client phone number: ";
                while (!(cin >> newClient.phoneNumber)) {
                    cout << "Invalid input. Please enter a number: ";
                    cin.clear();
                    clearInputBuffer();
                }
                clearInputBuffer();
                phoneBook.insert(newClient);
                break;
            }
            case 2: {
                cout << "Enter phone number to search: ";
                while (!(cin >> phone)) {
                    cout << "Invalid input. Please enter a number: ";
                    cin.clear();
                    clearInputBuffer();
                }
                clearInputBuffer();
                name = phoneBook.search(phone);
                if (name != "NOT FOUND") {
                    cout << "Client Found: " << name << endl;
                } else {
                    cout << "Client with phone " << phone << " not found." << endl;
                }
                break;
            }
            case 3: {
                cout << "Enter phone number to delete: ";
                while (!(cin >> phone)) {
                    cout << "Invalid input. Please enter a number: ";
                    cin.clear();
                    clearInputBuffer();
                }
                clearInputBuffer();
                phoneBook.remove(phone);
                break;
            }
            case 4:
                phoneBook.display();
                break;
            case 5:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 5);

    return 0;
}
