#include <iostream>
#include <vector>

using namespace std;

// Function to perform counting sort
void countingSort(vector<int>& arr) {
    // Find the maximum element in the array
    int k = 0;
    for (auto i : arr){
        if (i>k) { k = i; }
    }
    // Create a count array to store the count of each element
    //vector<int> count(k+1,0);
    int* count = new int[k+1];
    for (int i = 0; i < k+1; i++) { count[i] = 0; }
    // Count the occurrences of each element in the input array
    for (auto i : arr) {
        *(count+i)+=1;
    }
    // Reconstruct the sorted array from the count array
    int index = 0;
    for (int i = 0; i < k+1; i++) {
        while (*(count+i) > 0) {
            arr[index] = i;
            index++;
            *(count+i)-=1;
        }
    }
    delete[] count;
}

int main() {
    // Input array
    vector<int> arr = {4, 2, 2, 8, 3, 3, 1};

    // Display the original array
    cout << "Original Array: ";
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;

    // Perform counting sort
    countingSort(arr);

    // Display the sorted array
    cout << "Sorted Array: ";
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;

    return 0;
}
