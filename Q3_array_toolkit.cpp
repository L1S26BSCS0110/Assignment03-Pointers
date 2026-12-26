/*
 * Name       : Ayesha Qaisar
 * Reg No     : L1S26BSCS0110
 * Assignment : 03 - Pointers
 * Question   : Q3 - Array Toolkit
 */

#include <iostream>
using namespace std;

// arr[i]
void readArray(int arr[], int n);

// moving pointer, no [ ]
void printArray(const int* arr, int n);

// swap if low > high
void orderRange(int* low, int* high);

// *(arr + i), no [ ]
int countInRange(const int* arr, int n, int low, int high);

// *(arr + i), no [ ]
const int* findLast(const int* arr, int n, int value);

// moving pointer, no [ ]
void rotateLeft(int* arr, int n);

int main() {
    int arr[20];
    int n, low, high, value;

    cout << "Enter size: ";
    cin >> n;

    if (n < 1 || n > 20) {
        cout << "Invalid size!" << endl;
        return 0;
    }

    cout << "Enter the numbers: ";
    readArray(arr, n);

    cout << "Enter range: ";
    cin >> low >> high;

    cout << "Enter value to find: ";
    cin >> value;

    cout<< "Array: ";
    printArray(arr, n);

    orderRange(&low, &high);

    cout << endl;
    cout << "In range " << low << " to " << high << ": " << countInRange(arr, n, low, high) << endl;

    const int* result = findLast(arr, n, value);

    if (result != nullptr) {
        cout << "Last " << value << " at position " << (result - arr) + 1 << endl;
    }
    else {
        cout << value << " not found" << endl;
    }
  rotateLeft(arr, n);
    cout << "Rotated: ";
    printArray(arr, n);

    return 0;
}
// arr[i]
void readArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
}

// moving pointer, no [ ]
void printArray(const int* arr, int n) {
    const int* p = arr;

    for (int i = 0; i < n; i++) {
        cout << *p << " ";
        p++;
    }
}

// swap if low > high
void orderRange(int* low, int* high) {
    if (*low > *high) {
        int temp = *low;
        *low = *high;
        *high = temp;
    }
}

// *(arr + i), no [ ]
int countInRange(const int* arr, int n, int low, int high) {
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (*(arr + i) >= low && *(arr + i) <= high) {
            count++;
        }
    }

    return count;
}

// *(arr + i), no [ ]
const int* findLast(const int* arr, int n, int value) {
    for (int i = n - 1; i >= 0; i--) {
        if (*(arr + i) == value) {
            return arr + i;
        }
    }

    return nullptr;
}

// moving pointer, no [ ]
void rotateLeft(int* arr, int n) {
    int first = *arr;

    for (int* p = arr; p < arr + n - 1; p++) {
        *p = *(p + 1);
    }

    *(arr + n - 1) = first;
}
