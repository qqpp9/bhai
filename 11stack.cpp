#include <iostream>
#include <string>
#include <stack>
#include <limits>

using namespace std;

bool isBalanced(const string& expr) {
    stack<char> s;

    for (char ch : expr) {
        if (ch == '(' || ch == '{' || ch == '[') {
            s.push(ch);
        }
        else if (ch == ')' || ch == '}' || ch == ']') {
            if (s.empty()) {
                return false;
            }

            char topChar = s.top();
            s.pop();

            if ((ch == ')' && topChar != '(') ||
                (ch == '}' && topChar != '{') ||
                (ch == ']' && topChar != '[')) {
                return false;
            }
        }
    }

    return s.empty();
}

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    string userInput;
    int choice;

    do {
        cout << "\n--- Parenthesis Balance Checker ---" << endl;
        cout << "1. Check Expression" << endl;
        cout << "2. Exit" << endl;
        cout << "Enter your choice: ";

        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter 1 or 2: ";
            cin.clear();
            clearInputBuffer();
        }
        clearInputBuffer();

        if (choice == 1) {
            cout << "Enter an expression to check: ";
            getline(cin, userInput);

            if (isBalanced(userInput)) {
                cout << "Result: The expression is Balanced." << endl;
            } else {
                cout << "Result: The expression is Not Balanced." << endl;
            }
        }
    } while (choice != 2);

    cout << "Exiting program. Goodbye!" << endl;
    return 0;
}