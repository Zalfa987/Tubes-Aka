#include <iostream>
#include <chrono>

using namespace std;
using namespace std::chrono;

int powerIterative(int base, int exp) {
    int result = 1;
    while (exp > 0) {
        result *= base;
        exp--;
    }
    return result;
}

int powerRecursive(int base, int exp) {
    if (exp == 0) {
        return 1;
    } else {
        return base * powerRecursive(base, exp - 1);
    }
}

long long runBenchmark(bool isRecursive, int base, int exp, int iterations) {
    volatile long long dummySum = 0;
    auto start = high_resolution_clock::now();

    for(int i = 0; i < iterations; i++) {
        if (isRecursive) {
            dummySum += powerRecursive(base, exp);
        } else {
            dummySum += powerIterative(base, exp);
        }
    }

    auto stop = high_resolution_clock::now();
    return duration_cast<microseconds>(stop - start).count();
}

int main() {
    int choice = 0;

    const int ITERATIONS = 50000;
    const int TRIALS = 5;

    while (choice != 2) {
        cout << "1. Input Angka" << endl;
        cout << "2. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;

        if (choice == 1) {
            int base, exp;

            cout << "Masukkan Base: "; cin >> base;
            cout << "Masukkan Pangkat: "; cin >> exp;

            cout << "Sedang mengukur..." << endl;

            runBenchmark(false, base, exp, 10000);
            if(exp < 5000) runBenchmark(true, base, exp, 10000);

            long long bestIter = -1;
            for(int k=0; k<TRIALS; k++) {
                long long current = runBenchmark(false, base, exp, ITERATIONS);
                if (bestIter == -1 || current < bestIter) bestIter = current;
            }

            long long bestRec = -1;
            if (exp > 200000) {
                bestRec = -1;
            } else {
                for(int k=0; k<TRIALS; k++) {
                    long long current = runBenchmark(true, base, exp, ITERATIONS);
                    if (bestRec == -1 || current < bestRec) bestRec = current;
                }
            }

            cout << "------------------------------------------" << endl;
            cout << "ITERATIF       : " << bestIter << " microsecond" << endl;

            if (bestRec == -1) {
                cout << "REKURSIF       : SKIP (Takut Crash)" << endl;
            } else {
                cout << "REKURSIF       : " << bestRec << " microsecond" << endl;
            }
            cout << "------------------------------------------" << endl;
        }
    }

    return 0;
}