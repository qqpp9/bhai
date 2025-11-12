#include <iostream>
#include <vector>
#include <iomanip>

void swap(float *xp, float *yp) {
    float temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void bubbleSort(std::vector<float>& arr) {
    int n = arr.size();
    int i, j;
    bool swapped;
    for (i = 0; i < n - 1; i++) {
        swapped = false;
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = true;
            }
        }
        if (swapped == false)
            break;
    }
}

void displayTopScores(const std::vector<float>& arr, int topN) {
    int n = arr.size();
    
    if (n == 0) {
        std::cout << "No scores entered." << std::endl;
        return;
    }

    std::cout << "\n--- Top " << topN << " Scores ---" << std::endl;

    if (n < topN) {
        topN = n;
        std::cout << "(Displaying all " << n << " scores as n < " << topN << ")" << std::endl;
    }

    for (int i = 0; i < topN; ++i) {
        std::cout << "Top " << (i + 1) << ": " << arr[n - 1 - i] << "%" << std::endl;
    }
}

int main() {
    int n;
    std::vector<float> percentages;

    std::cout << "--- Student Percentage Sorter ---" << std::endl;
    std::cout << "Enter the number of students: ";
    std::cin >> n;

    if (n <= 0) {
        std::cout << "Invalid number of students. Exiting." << std::endl;
        return 1;
    }

    std::cout << "\nEnter " << n << " student percentages:" << std::endl;
    for (int i = 0; i < n; ++i) {
        float perc;
        std::cout << "Student " << (i + 1) << ": ";
        std::cin >> perc;
        percentages.push_back(perc);
    }

    bubbleSort(percentages);

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n--- All Percentages (Sorted Ascending) ---" << std::endl;
    for (int i = 0; i < n; i++) {
        std::cout << percentages[i] << "%";
        if (i < n - 1) {
            std::cout << ", ";
        }
    }
    std::cout << std::endl;

    displayTopScores(percentages, 5);

    return 0;
}
