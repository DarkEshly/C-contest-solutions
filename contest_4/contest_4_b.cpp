#include <algorithm>
#include <iostream>

using std::cin, std::cout, std::endl;

const int MAX_SIZE = 100000;
const int INDEX_FACTOR = 2;

void makeHeap(int numbers[], int index, int length) {
    int maxIndex = index;
    int maxNum = numbers[index];
    if (INDEX_FACTOR * index + 1 < length && numbers[INDEX_FACTOR * index + 1] > maxNum) {
        maxIndex = INDEX_FACTOR * index + 1;
        maxNum = numbers[INDEX_FACTOR * index + 1];
    }
    if (INDEX_FACTOR * index + INDEX_FACTOR < length &&
        numbers[INDEX_FACTOR * index + INDEX_FACTOR] > maxNum) {
        maxIndex = INDEX_FACTOR * index + INDEX_FACTOR;
        maxNum = numbers[INDEX_FACTOR * index + INDEX_FACTOR];
    }
    if (maxNum > numbers[index]) {
        std::swap(numbers[maxIndex], numbers[index]);
        makeHeap(numbers, maxIndex, length);
    }
}

void heapSort(int numbers[], int length) {
    for (int i = length / INDEX_FACTOR - 1; i >= 0; i--) {
        makeHeap(numbers, i, length);
    }
    for (int i = length - 1; i > 0; i--) {
        std::swap(numbers[0], numbers[i]);
        makeHeap(numbers, 0, i);
    }
}

int main()
{
    int numbers[MAX_SIZE];
    size_t n;
    cin >> n;
    for (size_t i = 0; i < n; i++) {
        int newNumber;
        cin >> newNumber;
        numbers[i] = newNumber;
    }
    heapSort(numbers, n);
    for (size_t i = 0; i < n; i++) {
        cout << numbers[i] << ' ';
    }
    cout << endl;
    return 0;
}
