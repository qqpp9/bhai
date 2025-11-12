#include <iostream>
#include <limits>
#include <algorithm>
#include <string>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int val) {
    if (root == nullptr) {
        cout << "Node with value " << val << " inserted." << endl;
        return new Node(val);
    }

    if (val < root->data) {
        root->left = insert(root->left, val);
    }
    else if (val > root->data) {
        root->right = insert(root->right, val);
    }
    else {
        cout << "Value " << val << " already exists. Duplicates not allowed." << endl;
    }
    return root;
}

int findLongestPath(Node* root) {
    if (root == nullptr) {
        return 0;
    }
    int leftHeight = findLongestPath(root->left);
    int rightHeight = findLongestPath(root->right);
    return 1 + max(leftHeight, rightHeight);
}

int findMinimum(Node* root) {
    if (root == nullptr) {
        return -1;
    }
    Node* current = root;
    while (current->left != nullptr) {
        current = current->left;
    }
    return current->data;
}

void mirrorTree(Node* root) {
    if (root == nullptr) {
        return;
    }

    mirrorTree(root->left);
    mirrorTree(root->right);

    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;
}

bool search(Node* root, int val) {
    if (root == nullptr) {
        return false;
    }
    if (root->data == val) {
        return true;
    }
    if (val < root->data) {
        return search(root->left, val);
    } else {
        return search(root->right, val);
    }
}

void deleteTree(Node* node) {
    if (node == nullptr) {
        return;
    }
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void displayMenu() {
    cout << "\n--- Binary Search Tree Menu ---" << endl;
    cout << "1. Insert a new node" << endl;
    cout << "2. Find number of nodes in longest path" << endl;
    cout << "3. Find minimum data value" << endl;
    cout << "4. Mirror the tree (swap left/right)" << endl;
    cout << "5. Search for a value" << endl;
    cout << "6. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    Node* root = nullptr;
    cout << "--- Initial Tree Construction ---" << endl;
    cout << "Enter values to insert (enter -1 to stop):" << endl;
    int initialValue;

    while (true) {
        cout << "Enter value: ";
        if (!(cin >> initialValue)) {
            cout << "Invalid input. Please enter an integer." << endl;
            cin.clear();
            clearInputBuffer();
            continue;
        }

        if (initialValue == -1) {
            break;
        }
        root = insert(root, initialValue);
    }

    int choice;
    int value;

    do {
        displayMenu();
        
        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            clearInputBuffer();
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                while (!(cin >> value)) {
                    cout << "Invalid input. Please enter an integer: ";
                    cin.clear();
                    clearInputBuffer();
                }
                clearInputBuffer();
                root = insert(root, value);
                break;
            case 2:
                if (root == nullptr) {
                    cout << "Tree is empty." << endl;
                } else {
                    cout << "Number of nodes in longest path: " << findLongestPath(root) << endl;
                }
                break;
            case 3:
                if (root == nullptr) {
                    cout << "Tree is empty." << endl;
                } else {
                    cout << "Minimum data value in the tree: " << findMinimum(root) << endl;
                }
                break;
            case 4:
                if (root == nullptr) {
                    cout << "Tree is empty. Nothing to mirror." << endl;
                } else {
                    mirrorTree(root);
                    cout << "Tree has been mirrored." << endl;
                }
                break;
            case 5:
                cout << "Enter value to search: ";
                while (!(cin >> value)) {
                    cout << "Invalid input. Please enter an integer: ";
                    cin.clear();
                    clearInputBuffer();
                }
                clearInputBuffer();
                if (search(root, value)) {
                    cout << "Value " << value << " was found in the tree." << endl;
                } else {
                    cout << "Value " << value << " was NOT found in the tree." << endl;
                }
                break;
            case 6:
                cout << "Exiting program. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 6);

    deleteTree(root);
    return 0;
}