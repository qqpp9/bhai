#include <iostream>
#include <string>
#include <vector>
#include <limits>

using namespace std;

struct Client {
    string name;
    string phoneNumber;

    Client() : name(""), phoneNumber("") {}

    Client(const string& n, const string& p) : name(n), phoneNumber(p) {}

    bool operator==(const Client& other) const {
        return name == other.name;
    }

    bool operator!=(const Client& other) const {
        return !(*this == other);
    }
};

enum EntryStatus {
    EMPTY,
    OCCUPIED,
    DELETED
};

class HashTable {
private:
    pair<Client, EntryStatus>* table;
    int currentSize;
    int tableSize;

    int getNextPrime(int n) const {
        if (n <= 1) return 2;
        while (true) {
            bool isPrime = true;
            for (int i = 2; i * i <= n; ++i) {
                if (n % i == 0) {
                    isPrime = false;
                    break;
                }
            }
            if (isPrime) return n;
            n++;
        }
    }

    int hash1(const string& key) const {
        unsigned long hashVal = 0;
        for (char ch : key) {
            hashVal = (hashVal * 37 + static_cast<unsigned long>(ch));
        }
        return static_cast<int>(hashVal % tableSize);
    }

    int hash2(const string& key) const {
        int R = getNextPrime(tableSize / 2);
        if (R == 0) R = 1; 
        
        unsigned long hashVal = 0;
        for (char ch : key) {
            hashVal = (hashVal * 19 + static_cast<unsigned long>(ch));
        }
        return static_cast<int>(R - (hashVal % R));
    }

    int doubleHashProbe(int initialIndex, int i, const string& key) const {
        long long step = static_cast<long long>(i) * hash2(key);
        long long rawIndex = initialIndex + step;
        return static_cast<int>(rawIndex % tableSize);
    }

public:
    HashTable(int size) : currentSize(0) {
        tableSize = getNextPrime(size);
        table = new pair<Client, EntryStatus>[tableSize];
        for (int i = 0; i < tableSize; ++i) {
            table[i] = {Client(), EMPTY};
        }
        cout << "Hash table (Double Hashing) created with size: " << tableSize << endl;
    }

    ~HashTable() {
        delete[] table;
    }

    bool insert(const Client& client) {
        if (currentSize >= tableSize / 2) { 
             cout << "Table is more than half full. Consider resizing (not implemented)." << endl;
        }

        int initialIndex = hash1(client.name);
        int i = 0;
        int firstDeletedPos = -1;

        while (i < tableSize) {
            int currentIndex = doubleHashProbe(initialIndex, i, client.name);

            if (table[currentIndex].second == EMPTY) {
                int insertPos = (firstDeletedPos != -1) ? firstDeletedPos : currentIndex;
                table[insertPos] = {client, OCCUPIED};
                currentSize++;
                cout << "Client '" << client.name << "' inserted at index " << insertPos << "." << endl;
                return true;
            } else if (table[currentIndex].second == DELETED) {
                if (firstDeletedPos == -1) {
                    firstDeletedPos = currentIndex;
                }
            } else if (table[currentIndex].second == OCCUPIED && table[currentIndex].first == client) {
                table[currentIndex].first.phoneNumber = client.phoneNumber;
                cout << "Client '" << client.name << "' already exists. Phone number updated at index " << currentIndex << "." << endl;
                return true;
            }
            i++;
        }

        if (firstDeletedPos != -1) {
            table[firstDeletedPos] = {client, OCCUPIED};
            currentSize++;
            cout << "Client '" << client.name << "' inserted at first available DELETED slot " << firstDeletedPos << "." << endl;
            return true;
        }

        cout << "Error: Hash table is full or could not find an empty slot for '" << client.name << "'." << endl;
        return false;
    }

    Client* search(const string& name) {
        int initialIndex = hash1(name);
        int i = 0;

        while (i < tableSize) {
            int currentIndex = doubleHashProbe(initialIndex, i, name);

            if (table[currentIndex].second == EMPTY) {
                return nullptr;
            }
            else if (table[currentIndex].second == OCCUPIED && table[currentIndex].first.name == name) {
                return &table[currentIndex].first;
            }
            i++;
        }
        return nullptr;
    }

    bool remove(const string& name) {
        int initialIndex = hash1(name);
        int i = 0;

        while (i < tableSize) {
            int currentIndex = doubleHashProbe(initialIndex, i, name);

            if (table[currentIndex].second == EMPTY) {
                cout << "Client '" << name << "' not found." << endl;
                return false;
            } else if (table[currentIndex].second == OCCUPIED && table[currentIndex].first.name == name) {
                table[currentIndex].second = DELETED;
                currentSize--;
                cout << "Client '" << name << "' removed from index " << currentIndex << "." << endl;
                return true;
            }
            i++;
        }
        cout << "Client '" << name << "' not found after full probe." << endl;
        return false;
    }

    void display() const {
        cout << "\n--- Hash Table Contents (" << currentSize << "/" << tableSize << " occupied) ---" << endl;
        cout << "Collision Handling Method: Double Hashing" << endl;

        for (int i = 0; i < tableSize; ++i) {
            cout << "[" << i << "]: ";
            if (table[i].second == OCCUPIED) {
                cout << "OCCUPIED - Name: " << table[i].first.name << ", Phone: " << table[i].first.phoneNumber;
            } else if (table[i].second == DELETED) {
                cout << "DELETED";
            } else {
                cout << "EMPTY";
            }
            cout << endl;
        }
        cout << "--------------------------------------" << endl;
    }
};

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    int tableInitialSize;
    cout << "Enter the initial desired size for the telephone book hash table: ";
    while (!(cin >> tableInitialSize) || tableInitialSize <= 0) {
        cout << "Invalid input. Please enter a positive integer for table size: ";
        cin.clear();
        clearInputBuffer();
    }
    clearInputBuffer();

    HashTable phoneBook(tableInitialSize);
    int choice;

    do {
        cout << "\n--- Telephone Book Menu (Double Hashing) ---" << endl;
        cout << "1. Insert Client" << endl;
        cout << "2. Search Client" << endl;
        cout << "3. Delete Client" << endl;
        cout << "4. Display All Clients" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";

        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            clearInputBuffer();
        }
        clearInputBuffer();

        string name, phoneNumber;
        Client* foundClient;

        switch (choice) {
            case 1: {
                cout << "Enter client name: ";
                getline(cin, name);
                cout << "Enter client phone number: ";
                getline(cin, phoneNumber);
                phoneBook.insert(Client(name, phoneNumber));
                break;
            }
            case 2: {
                cout << "Enter name to search: ";
                getline(cin, name);
                foundClient = phoneBook.search(name);
                if (foundClient) {
                    cout << "Client Found: Name: " << foundClient->name
                                 << ", Phone: " << foundClient->phoneNumber << endl;
                } else {
                    cout << "Client '" << name << "' not found." << endl;
                }
                break;
            }
            case 3: {
                cout << "Enter name to delete: ";
                getline(cin, name);
                phoneBook.remove(name);
                break;
            }
            case 4: {
                phoneBook.display();
                break;
            }
            case 5:
                cout << "Exiting program. Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
    } while (choice != 5);

    return 0;
}
