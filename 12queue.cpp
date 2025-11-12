#include <iostream>
#include <string>
#include <limits>

using namespace std;

struct PizzaOrder {
    int orderId;
    string customerName;
    string pizzaDetails;

    PizzaOrder() : orderId(0), customerName(""), pizzaDetails("") {}

    PizzaOrder(int id, const string& name, const string& details)
        : orderId(id), customerName(name), pizzaDetails(details) {}

    void display() const {
        cout << "Order ID: " << orderId
             << ", Customer: " << customerName
             << ", Pizza: " << pizzaDetails << endl;
    }
};

class PizzaParlorQueue {
private:
    PizzaOrder* orders;
    int maxOrders;
    int front;
    int rear;
    int currentSize;
    int nextOrderId;

public:
    PizzaParlorQueue(int maxCapacity) : maxOrders(maxCapacity), nextOrderId(1) {
        orders = new PizzaOrder[maxOrders];
        front = -1;
        rear = -1;
        currentSize = 0;
        cout << "Pizza Parlor job queue initialized with max capacity of "
             << maxOrders << " orders." << endl;
    }

    ~PizzaParlorQueue() {
        delete[] orders;
    }

    bool isEmpty() const {
        return currentSize == 0;
    }

    bool isFull() const {
        return currentSize == maxOrders;
    }

    void addJob() {
        if (isFull()) {
            cout << "\nQueue is full. Cannot accept new orders." << endl;
            return;
        }

        string customerName, pizzaDetails;
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter Customer Name: ";
        getline(cin, customerName);

        cout << "Enter Pizza Details (e.g., Large Pepperoni): ";
        getline(cin, pizzaDetails);

        rear = (rear + 1) % maxOrders;
        
        orders[rear] = PizzaOrder(nextOrderId++, customerName, pizzaDetails);
        currentSize++;

        if (front == -1) {
            front = 0;
        }
        cout << "Order " << orders[rear].orderId << " added to the queue." << endl;
    }

    void deleteJob() {
        if (isEmpty()) {
            cout << "\nQueue is empty. No orders to serve." << endl;
            return;
        }

        PizzaOrder servedOrder = orders[front];
        currentSize--;

        if (isEmpty()) {
            front = -1;
            rear = -1;
        } else {
            front = (front + 1) % maxOrders;
        }

        cout << "\nOrder served (deleted from queue): ";
        servedOrder.display();
        cout << "Remaining orders in queue: " << currentSize << endl;
    }

    void displayQueue() const {
        if (isEmpty()) {
            cout << "\nQueue is empty. No orders to display." << endl;
            return;
        }

        cout << "\nCurrent Orders in Queue (" << currentSize << "/"
             << maxOrders << "):\n";
        
        for (int i = 0; i < currentSize; ++i) {
            int index = (front + i) % maxOrders;
            orders[index].display();
        }
    }
};

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void displayMenu() {
    cout << "\n--- Job Queue (Pizza Parlor) ---" << endl;
    cout << "1. Add Order (Job)" << endl;
    cout << "2. Serve Order (Delete Job)" << endl;
    cout << "3. Display All Orders" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    int maxCapacity;
    cout << "Enter maximum number of orders (M): ";
    
    while (!(cin >> maxCapacity) || maxCapacity <= 0) {
        cout << "Invalid input. Please enter a positive number: ";
        cin.clear();
        clearInputBuffer();
    }

    PizzaParlorQueue jobQueue(maxCapacity);
    int choice;

    do {
        displayMenu();
        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            clearInputBuffer();
        }

        switch (choice) {
            case 1:
                jobQueue.addJob();
                break;
            case 2:
                jobQueue.deleteJob();
                break;
            case 3:
                jobQueue.displayQueue();
                break;
            case 4:
                cout << "\nExiting system. Goodbye!" << endl;
                break;
            default:
                cout << "\nInvalid choice. Please try again." << endl;
        }
    } while (choice != 4);

    return 0;
}