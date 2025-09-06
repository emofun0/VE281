#ifndef VE281P1_SORT_HPP
#define VE281P1_SORT_HPP

#include <vector>
#include <stdlib.h>
#include <functional>

template<typename T, typename Compare>
void bubble_sort(std::vector<T> &vector, Compare comp = std::less<T>()) {
    int n = static_cast<int>(vector.size());
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (comp(vector[j + 1], vector[j])) {
                std::swap(vector[j], vector[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

template<typename T, typename Compare>
void insertion_sort(std::vector<T> &vector, Compare comp = std::less<T>()) {
    int n = static_cast<int> (vector.size());
    for (int i = 1; i < n; i++) {
        T key = vector[i];
        int j = i - 1;

        // Move elements of arr[0..i-1], that are greater than key,
        // to one position ahead of their current position
        while (j >= 0 && comp(key, vector[j])) {
            vector[j + 1] = vector[j];
            j--;
        }
        vector[j + 1] = key;
    }
}

template<typename T, typename Compare>
void selection_sort(std::vector<T> &vector, Compare comp = std::less<T>()) {
    auto n = static_cast<unsigned int>(vector.size());
    for (unsigned int i = 0; i < n / 2; i++) {
        auto min = i;
        auto max = i;
        for (unsigned int j = i + 1; j < n - i; j++) {
            if (comp(vector[j], vector[min])) {
                min = j;
            } else if (!comp(vector[j], vector[max])) {
                max = j;
            }
        }
        if (min != i) {
            std::swap(vector[i], vector[min]);
            if (max == i) {
                max = min;
            }
        }
        if (n - i - 1 != max) {
            std::swap(vector[n - i - 1], vector[max]);
        }
    }
}

template<typename T, typename Compare>
void merge(std::vector<T>& arr, int l, int m, int r, Compare comp) {
    int n1 = m - l + 1;
    int n2 = r - m;
    std::vector<T> L(n1);
    std::vector<T> R(n2);
    for (int i = 0; i < n1; i++) {
        L[i] = arr[l + i];
    }
    for (int i = 0; i < n2; i++) {
        R[i] = arr[m + 1 + i];
    }
    int i = 0;
    int j = 0;
    int k = l;
    while (i < n1 and j < n2) {
        if (!comp(R[j], L[i])) {
            arr[k++] = L[i++];
        } else{
            arr[k++] = R[j++];
        }
    }
    while (i < n1) {
        arr[k++] = L[i++];
    }
    while (j < n2) {
        arr[k++] = R[j++];
    }
}

template<typename T, typename Compare>
void merge_helper(std::vector<T>& arr, int l, int r, Compare comp) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_helper(arr, l, m, comp);
        merge_helper(arr, m + 1, r, comp);
        merge(arr, l, m, r, comp);
    }
}

template<typename T, typename Compare>
void merge_sort(std::vector<T> &vector, Compare comp = std::less<T>()) {
    int n = static_cast<int>(vector.size());
    merge_helper(vector, 0, n - 1, comp);
}

template<typename T, typename Compare>
int partition(std::vector<T>& arr, int low, int high, Compare comp) {
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (!comp(arr[high], arr[j])) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return (i + 1);
}

template<typename T, typename Compare>
int partition_extra(std::vector<T>& arr, int low, int high, Compare comp) {
    T pivot = arr[high];
    std::vector<T> helper(high + 1);
    int head = low, tail = high;
    for (int i = low; i < high; i++) {
        if (comp(arr[i], pivot)) {
            helper[head] = arr[i];
            head++;
        } else {
            helper[tail] = arr[i];
            tail--;
        }
    }
    helper[head] = pivot;
    for (int i = low; i < high + 1; i++) {
        arr[i] = helper[i];
    }
    return head;
}

template<typename T, typename Compare>
void quick_helper(std::vector<T>& arr, int low, int high, Compare comp) {
    if (low < high) {
        int pi = partition(arr, low, high, comp);
        quick_helper(arr, low, pi - 1, comp);
        quick_helper(arr, pi + 1, high, comp);
    }
}

template<typename T, typename Compare>
void quick_helper_extra(std::vector<T>& arr, int low, int high, Compare comp) {
    if (low < high) {
        int pi = partition_extra(arr, low, high, comp);
        quick_helper(arr, low, pi - 1, comp);
        quick_helper(arr, pi + 1, high, comp);
    }
}

template<typename T, typename Compare>
void quick_sort_extra(std::vector<T> &vector, Compare comp = std::less<T>()) {
    int n = static_cast<int>(vector.size());
    quick_helper_extra(vector, 0, n - 1, comp);
}

template<typename T, typename Compare>
void quick_sort_inplace(std::vector<T> &vector, Compare comp = std::less<T>()) {
    int n = static_cast<int>(vector.size());
    quick_helper(vector, 0, n - 1, comp);
}

#endif //VE281P1_SORT_HPP