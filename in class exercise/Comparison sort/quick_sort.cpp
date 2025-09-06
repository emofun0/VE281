#include <iostream>
#include <vector>

// Function to partition the array into two sub-arrays based on a pivot element
// Elements smaller than the pivot are on the left, and elements greater than
// the pivot are on the right.
int partition(std::vector<int>& arr, int low, int high) {
    int pivot = arr[high]; // Choose the rightmost element as the pivot
    int i = low; // Index of the smaller element
    int j = high - 1;

    while (i < j) {
        while (arr[i] < pivot) { i++; }
        while (arr[j] >= pivot) { j--; }
        if (i > high or j < 0 or i >= j) { break; }
        std::swap(arr[i], arr[j]);
    }

    // Swap arr[i+1] and arr[high] (or the pivot)
    std::swap(arr[i], arr[high]);
    return i;
}

// Function to perform Quick Sort
void quickSort(std::vector<int>& arr, int low, int high) {
    if (low < high) {
        // Partition the array into two subarrays
        int pi = partition(arr, low, high);
        // Recursively sort the subarrays
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Function to print an array
void printArray(const std::vector<int>& arr) {
    for (int num : arr) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
}

int main() {
    std::vector<int> arr;
    int n = 10000; int j;
    for (int i = 0; i < n; i++) {
        j = (rand() % (32768));
        arr.push_back(j);
    }

    std::cout << "Original Array: ";
    printArray(arr);

    quickSort(arr, 0, n - 1);

    std::cout << "Sorted Array: ";
    printArray(arr);

    return 0;
}
