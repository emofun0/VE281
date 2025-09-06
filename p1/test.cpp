#include <iostream>
#include "sort.hpp"
#include <random>

using namespace std;

void printArray(const vector<int>& arr) {
    for (int num : arr) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
}

bool isSorted(const vector<int> &arr) {
    for (size_t i = 0; i < arr.size() - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}

int main() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> d(0, 32767);

    int n = 1000;
    vector<int> v(0);
    for (int i = 0; i < n; i++) {
        v.push_back(d(gen));
    }
    printArray(v);
    selection_sort(v, less<int>());
    printArray(v);
    cout << isSorted(v) << endl;
    return 0;
}
