#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>

template<typename T>
int partition(std::vector<T>& arr, int low, int high) {
    T pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

template<typename T>
void quickSort(std::vector<T>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

template<typename T>
void merge(std::vector<T>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    std::vector<T> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) arr[k++] = (L[i] <= R[j]) ? \
    L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

template<typename T>
void mergeSort(std::vector<T>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

template<typename T>
void heapify(std::vector<T>& arr, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    if (l < n && arr[l] > arr[largest]) largest = l;
    if (r < n && arr[r] > arr[largest]) largest = r;
    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

template<typename T>
void heapSort(std::vector<T>& arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

int main() {
    std::vector<int> sizes = {10000, 50000, 100000, 500000};
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 1000000);
    
    std::cout << "Size,Quick Sort (ms),Merge Sort (ms), \
    Heap Sort (ms)" << std::endl;
    
    for (int size : sizes) {
        std::vector<int> base_arr(size);
        for (int& v : base_arr) v = dis(gen);
        
        auto arr1 = base_arr;
        auto start = std::chrono::high_resolution_clock::now();
        quickSort(arr1, 0, arr1.size() - 1);
        auto end = std::chrono::high_resolution_clock::now();
        double time_quick = std::chrono::duration<double,\
        std::milli>(end - start).count();
        
        auto arr2 = base_arr;
        start = std::chrono::high_resolution_clock::now();
        mergeSort(arr2, 0, arr2.size() - 1);
        end = std::chrono::high_resolution_clock::now();
        double time_merge = std::chrono::duration<double,\
        std::milli>(end - start).count();
        
        auto arr3 = base_arr;
        start = std::chrono::high_resolution_clock::now();
        heapSort(arr3);
        end = std::chrono::high_resolution_clock::now();
        double time_heap = std::chrono::duration<double,\
        std::milli>(end - start).count();
        
        std::cout << size << "," << time_quick << "," <<\
        time_merge << "," << time_heap << std::endl;
    }
    return 0;
}