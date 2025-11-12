#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

const int ROWS = 10;
const int SEATS = 7;

struct SeatNode {
    int seatNo;
    SeatNode* prev;
    SeatNode* next;

    SeatNode(int s) : seatNo(s), prev(nullptr), next(nullptr) {}
};

class SeatRow {
private:
    SeatNode* head;

public:
    SeatRow() : head(nullptr) {}

    ~SeatRow() {
        SeatNode* current = head;
        while (current != nullptr) {
            SeatNode* next = current->next;
            delete current;
            current = next;
        }
    }

    bool isSeatAvailable(int seatNo) {
        SeatNode* current = head;
        while (current != nullptr) {
            if (current->seatNo == seatNo) {
                return true;
            }
            if (current->seatNo > seatNo) {
                return false;
            }
            current = current->next;
        }
        return false;
    }

    void bookSeat(int seatNo) {
        if (head == nullptr) {
            cout << "Row is empty or seat not available." << endl;
            return;
        }

        if (head->seatNo == seatNo) {
            SeatNode* temp = head;
            head = head->next;
            if (head != nullptr) {
                head->prev = nullptr;
            }
            delete temp;
            cout << "Seat " << seatNo << " booked successfully." << endl;
            return;
        }

        SeatNode* current = head;
        while (current != nullptr && current->seatNo != seatNo) {
            current = current->next;
        }

        if (current == nullptr) {
            cout << "Seat " << seatNo << " is already booked or invalid." << endl;
            return;
        }

        if (current->next != nullptr) {
            current->next->prev = current->prev;
        }
        if (current->prev != nullptr) {
            current->prev->next = current->next;
        }
        
        delete current;
        cout << "Seat " << seatNo << " booked successfully." << endl;
    }

    void cancelBooking(int seatNo) {
        if (isSeatAvailable(seatNo)) {
            cout << "Seat " << seatNo << " is already available. Cannot cancel." << endl;
            return;
        }

        SeatNode* newSeat = new SeatNode(seatNo);

        if (head == nullptr || head->seatNo > seatNo) {
            newSeat->next = head;
            if (head != nullptr) {
                head->prev = newSeat;
            }
            head = newSeat;
            cout << "Booking for seat " << seatNo << " cancelled (added to list)." << endl;
            return;
        }

        SeatNode* current = head;
        while (current->next != nullptr && current->next->seatNo < seatNo) {
            current = current->next;
        }

        newSeat->next = current->next;
        if (current->next != nullptr) {
            current->next->prev = newSeat;
        }
        current->next = newSeat;
        newSeat->prev = current;
        cout << "Booking for seat " << seatNo << " cancelled (added to list)." << endl;
    }

    void displayAvailable() const {
        SeatNode* current = head;
        if (current == nullptr) {
            cout << "--- All seats booked ---";
        }
        while (current != nullptr) {
            cout << "[" << setfill('0') << setw(2) << current->seatNo << "] ";
            current = current->next;
        }
    }
};

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    SeatRow theater[ROWS];

    for (int i = 0; i < ROWS; ++i) {
        for (int j = 1; j <= SEATS; ++j) {
            theater[i].cancelBooking(j);
        }
    }

    theater[0].bookSeat(3);
    theater[0].bookSeat(4);
    theater[1].bookSeat(1);
    theater[1].bookSeat(5);
    theater[1].bookSeat(7);
    theater[3].bookSeat(2);
    theater[5].bookSeat(1);
    theater[5].bookSeat(2);
    theater[5].bookSeat(3);
    theater[5].bookSeat(4);
    theater[5].bookSeat(5);
    theater[5].bookSeat(6);
    theater[5].bookSeat(7);
    theater[8].bookSeat(6);

    cout << "Initial random bookings have been set." << endl;

    int choice;
    do {
        cout << "\n\n--- Cinemax Booking System ---" << endl;
        cout << "1. Display Available Seats" << endl;
        cout << "2. Book a Seat" << endl;
        cout << "3. Cancel a Booking" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            clearInputBuffer();
        }
        clearInputBuffer();

        int row, seat;

        switch (choice) {
            case 1:
                cout << "\n--- Available Seats ---" << endl;
                for (int i = 0; i < ROWS; ++i) {
                    cout << "Row " << setw(2) << i + 1 << ": ";
                    theater[i].displayAvailable();
                    cout << endl;
                }
                break;
            case 2:
                cout << "Enter Row (1-" << ROWS << "): ";
                while (!(cin >> row) || row < 1 || row > ROWS) {
                    cout << "Invalid row. Enter (1-" << ROWS << "): "; cin.clear(); clearInputBuffer();
                }
                cout << "Enter Seat (1-" << SEATS << "): ";
                while (!(cin >> seat) || seat < 1 || seat > SEATS) {
                    cout << "Invalid seat. Enter (1-" << SEATS << "): "; cin.clear(); clearInputBuffer();
                }
                clearInputBuffer();
                
                if (theater[row - 1].isSeatAvailable(seat)) {
                    theater[row - 1].bookSeat(seat);
                } else {
                    cout << "Seat " << seat << " in Row " << row << " is already booked or invalid." << endl;
                }
                break;
            case 3:
                cout << "Enter Row (1-" << ROWS << "): ";
                while (!(cin >> row) || row < 1 || row > ROWS) {
                    cout << "Invalid row. Enter (1-" << ROWS << "): "; cin.clear(); clearInputBuffer();
                }
                cout << "Enter Seat (1-" << SEATS << "): ";
                while (!(cin >> seat) || seat < 1 || seat > SEATS) {
                    cout << "Invalid seat. Enter (1-" << SEATS << "): "; cin.clear(); clearInputBuffer();
                }
                clearInputBuffer();
                theater[row - 1].cancelBooking(seat);
                break;
            case 4:
                cout << "Exiting system. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 4);

    return 0;
}