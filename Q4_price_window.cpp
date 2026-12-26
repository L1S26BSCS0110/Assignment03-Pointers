/*
 * Name       : Ayesha Qaisar
 * Reg No     : L1S26BSCS0110
 * Assignment : 03 - Pointers
 * Question   : Q4 - Price Window
 */

#include <iostream>
#include <fstream>
using namespace std;

// moving pointer, no [ ]
int windowSum(const int* start, int len);

// first..last inclusive, no [ ]
const int* highest(const int* first, const int* last);

int main() {
    ifstream infile("prices.txt");

    if (!infile) {
        cout << "prices.txt not found!" << endl;
        return 0;
    }

    int w;
    if (!(infile >> w) || w <= 0) {
        cout << "Invalid window size!" << endl;
        infile.close();
        return 0;
    }

    int prices[60];
    int n = 0;

    while (n < 60 && infile >> prices[n]) {
        n++;
    }

    infile.close();

    if (n < w) {
        cout << "Not enough prices!" << endl;
        return 0;
    }

    ofstream outfile("windows.txt");

    int bestTotal = 0;
    int bestStart = 0;

    for (int k = 0; k <= n - w; k++) {
        int total = windowSum(prices + k, w);

        outfile << "Days " << k + 1 << "-" << k + w<< ": " << total << endl;
        if (k == 0 || total > bestTotal) {
            bestTotal = total;
            bestStart = k;
        }
    }

    outfile.close();

    const int* highestPrice = highest(prices, prices + n - 1);

    cout << "Days read: " << n << endl;
    cout << "Window size: " << w << endl;
    cout << "Best window: days " << bestStart + 1 << "-" << bestStart + w << ", total " << bestTotal <<endl;
    cout << "Average in best window: "  << (double)bestTotal / w << endl;
    cout << "Highest price: " << *highestPrice << " on day " << (highestPrice - prices) + 1 << endl;

    return 0;
}

// moving pointer, no [ ]
int windowSum(const int* start, int len) {
    int total = 0;

    for (int i = 0; i < len; i++) {
        total += *start;
        start++;
    }

    return total;
}

// first..last inclusive, no [ ]
const int* highest(const int* first, const int* last) {
    const int* result = first;

    for (const int* p = first + 1; p <= last; p++) {
        if (*p > *result) {
            result = p;
        }
    }

    return result;
}
