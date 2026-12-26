/*
 * Name       : Ayesha Qaisar
 * Reg No     : L1S26BSCS0110
 * Assignment : 03 - Pointers
 * Question   : Q5 - Seat Booking
 */

#include <iostream>
#include <fstream>
using namespace std;

// row[i]
void loadSeats(int* row, int n);

// moving pointer, no [ ]
void saveSeats(const int* row, int n);

// *(first + i), no [ ]
bool allSame(const int* first, int count, int value);

// moving pointer, no [ ]
void markSeats(int* first, int count, int value);

// *(row + i), no [ ]
int countFree(const int* row, int n);

int main() {
    int row[20];
    int choice;
    int start, count;

    loadSeats(row, 20);

    do {
        cout << "===== Seat Booking =====" << endl;
        cout << "1. Show seats" << endl;
        cout << "2. Book seats" << endl;
        cout << "3. Cancel seats" << endl;
        cout << "4. Count free seats" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Seats: ";

            for (int i = 0; i < 20; i++) {
                if (row[i] == 1) {
                    cout << "X";
                }
                else {
                    cout << ".";
                }
            }

            cout << endl;
        }
        else if (choice == 2) {
            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (count < 1 || start < 1 || start + count - 1 > 20) {
                cout << "Invalid seats!" << endl;
            }
            else if (!allSame(row + start - 1, count, 0)) {
                cout << "Seats not available!" << endl;
            }
            else {
                markSeats(row + start - 1, count, 1);
                saveSeats(row, 20);
                cout << "Booked seats " << start << " to "  << start + count - 1 << "." << endl;
            }
        }
        else if (choice == 3) {
            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (count < 1 || start < 1 || start + count - 1 > 20) {
                cout << "Invalid seats!" << endl;
            }
            else if (!allSame(row + start - 1, count, 1)) {
                cout << "Those seats are not all booked!" << endl;
            }
            else {
                markSeats(row + start - 1, count, 0);
                saveSeats(row, 20);

                cout << "Cancelled seats " << start << " to "  << start + count - 1 << "." << endl;
            }
        }
        else if (choice == 4) {
            cout << "Free seats: " << countFree(row, 20) << endl;
        }
        else if (choice == 5) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice!" << endl;
        }

        cout << endl;

    } while (choice != 5);

    return 0;
}

// row[i]
void loadSeats(int* row, int n) {
    ifstream infile("seats.txt");

    if (!infile) {
        for (int i = 0; i < n; i++) {
            row[i] = 0;
        }
    }
    else {
        for (int i = 0; i < n; i++) {
            if (!(infile >> row[i])) {
                row[i] = 0;
            }
        }

        infile.close();
    }
}

// moving pointer, no [ ]
void saveSeats(const int* row, int n) {
    ofstream outfile("seats.txt");

    for (int i = 0; i < n; i++) {
        outfile << *row << " ";
        row++;
    }

    outfile.close();
}

// *(first + i), no [ ]
bool allSame(const int* first, int count, int value) {
    for (int i = 0; i < count; i++) {
        if (*(first + i) != value) {
            return false;
        }
    }

    return true;
}

// moving pointer, no [ ]
void markSeats(int* first, int count, int value) {
    for (int i = 0; i < count; i++) {
        *first = value;
        first++;
    }
}

// *(row + i), no [ ]
int countFree(const int* row, int n) {
    int freeCount = 0;

    for (int i = 0; i < n; i++) {
        if (*(row + i) == 0) {
            freeCount++;
        }
    }

    return freeCount;
}
