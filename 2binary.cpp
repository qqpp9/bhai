#include <iostream>
#include <vector>
#include <algorithm>

bool binarySearch(const std::vector<int>& arr, int target) {
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            return true;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return false;
}

int main() {
    int numStudents;
    std::vector<int> attendedRollNumbers;

    std::cout << "--- Student Attendance Entry ---" << std::endl;
    std::cout << "Enter the number of students who attended the training: ";
    std::cin >> numStudents;

    std::cout << "Enter " << numStudents << " roll numbers (in any random order):" << std::endl;
    for (int i = 0; i < numStudents; ++i) {
        int roll;
        std::cout << "Roll number " << (i + 1) << ": ";
        std::cin >> roll;
        attendedRollNumbers.push_back(roll);
    }

    std::sort(attendedRollNumbers.begin(), attendedRollNumbers.end());
    std::cout << "\nData entry complete. Roll numbers have been sorted for binary search." << std::endl;

    int choice;
    do {
        std::cout << "\n--- Attendance Search Menu ---" << std::endl;
        std::cout << "1. Search for a roll number (Binary Search)" << std::endl;
        std::cout << "2. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        if (choice == 1) {
            int searchRollNumber;
            std::cout << "\nEnter the roll number to search: ";
            std::cin >> searchRollNumber;

            bool found = binarySearch(attendedRollNumbers, searchRollNumber);

            if (found) {
                std::cout << "Result: Roll number " << searchRollNumber << " ATTENDED the training program." << std::endl;
            } else {
                std::cout << "Result: Roll number " << searchRollNumber << " DID NOT ATTEND the training program." << std::endl;
            }
        } else if (choice == 2) {
            std::cout << "Exiting program. Goodbye!" << std::endl;
        } else {
            std::cout << "Invalid choice. Please enter 1 or 2." << std::endl;
        }

    } while (choice != 2);

    return 0;
}
