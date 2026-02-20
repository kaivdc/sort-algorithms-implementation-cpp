#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>
using namespace std;
using namespace std::chrono;

void merge(vector<int>& arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; ++i) L[i] = arr[l + i];
    for (int j = 0; j < n2; ++j) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2)
        if ((L[i] <= R[j]))
        {
            arr[k++] = L[i++];
        }
        else
        {
            arr[k++] = R[j++];
        }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<int>& arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (arr[j] < pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && arr[l] > arr[largest]) largest = l;
    if (r < n && arr[r] > arr[largest]) largest = r;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; --i)
        heapify(arr, n, i);
    for (int i = n - 1; i > 0; --i) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

vector<int> generateRandomArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; ++i)
        arr[i] = rand() % 100000;
    return arr;
}

vector<int> generateSortedArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; ++i)
        arr[i] = i;
    return arr;
}

vector<int> generateReversedArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; ++i)
        arr[i] = size - i;
    return arr;
}

long long measureSortTime(void (*sortFunc)(vector<int>&), vector<int> arr) {
    auto start = high_resolution_clock::now();
    sortFunc(arr);
    auto end = high_resolution_clock::now();
    return duration_cast<milliseconds>(end - start).count();
}

long long measureMergeTime(vector<int> arr) {
    auto start = high_resolution_clock::now();
    mergeSort(arr, 0, arr.size() - 1);
    auto end = high_resolution_clock::now();
    return duration_cast<milliseconds>(end - start).count();
}

long long measureQuickTime(vector<int> arr) {
    auto start = high_resolution_clock::now();
    quickSort(arr, 0, arr.size() - 1);
    auto end = high_resolution_clock::now();
    return duration_cast<milliseconds>(end - start).count();
}

int main() {
    srand(time(0));
    const int SIZE = 3000;

    vector<int> randomArr = generateRandomArray(SIZE);
    vector<int> sortedArr = generateSortedArray(SIZE);
    vector<int> reversedArr = generateReversedArray(SIZE);

    long long quickRand = measureQuickTime(randomArr);
    long long quickSorted = measureQuickTime(sortedArr);
    long long quickRev = measureQuickTime(reversedArr);

    long long mergeRand = measureMergeTime(randomArr);
    long long mergeSorted = measureMergeTime(sortedArr);
    long long mergeRev = measureMergeTime(reversedArr);

    long long heapRand = measureSortTime(heapSort, randomArr);
    long long heapSorted = measureSortTime(heapSort, sortedArr);
    long long heapRev = measureSortTime(heapSort, reversedArr);

    cout << "QuickSort : " << endl 
        << setw(18) << "Random : " << quickRand << endl 
        << setw(18) << "Sorted : " << quickSorted << endl
        << setw(18) << "Reverse Sorted : " << quickRev << endl << endl;

    cout << "MergeSort : " << endl
        << setw(18) << "Random: " << mergeRand << endl
        << setw(18) << "Sorted: " << mergeSorted << endl
        << setw(18) << "Reversed: " << mergeRev << endl << endl;

    cout << "HeapSort : " << endl
        << setw(18) << "Random: " << heapRand << endl
        << setw(18) << "Sorted: " << heapSorted << endl
        << setw(18) << "Reversed: " << heapRev << endl << endl;

    system("pause");
    return 0;
}
