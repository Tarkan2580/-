#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <chrono>
using namespace std;

const int N = 10000;

void average_case(long long* array, int n, int m) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dis(m, m * 10);
    for (int i = 0; i < n; i++)
        array[i] = dis(gen);
}

unsigned long long counting_sort(long long* a, int n, int m) {
    int mn = m;
    int mx = m * 10;
    int r = mx - mn + 1;

    vector<long long> v(r, 0);
    vector<long long> p(n);
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < n; i++)
        v[a[i] - mn]++;
    for (int i = 1; i < r; i++)
        v[i] += v[i - 1];
    for (int i = n - 1; i >= 0; i--)
        p[--v[a[i] - mn]] = a[i];
    for (int i = 0; i < n; i++)
        a[i] = p[i];

    auto stop = chrono::steady_clock::now();
    return chrono::duration_cast<chrono::nanoseconds>(stop - start).count();
}

void counting_by_digit(long long* a, long long* p, int n, long long exp) {
    long long v[10] = { 0 };

    for (int i = 0; i < n; i++)
        v[(a[i] / exp) % 10]++;
    for (int d = 1; d < 10; d++)
        v[d] += v[d - 1];
    for (int i = n - 1; i >= 0; i--) {
        int d = ((a[i] / exp) % 10);
        p[--v[d]] = a[i];
    }
    for (int i = 0; i < n; i++)
        a[i] = p[i];
}

unsigned long long radix_sort(long long* a, int n, int m) {

    long long mx = m * 10;
    vector<long long> p(n);
    long long exp = 1;
    auto start = chrono::steady_clock::now();
    while (mx / exp > 0) {
        counting_by_digit(a, p.data(), n, exp);
        exp *= 10;
    }
    auto stop = chrono::steady_clock::now();
    return chrono::duration_cast<chrono::nanoseconds>(stop - start).count();
}

void copy_array(long long* arr1, long long* arr2, int n) {
    for (int i = 0; i < n; i++)
        arr1[i] = arr2[i];
}

void is_sorted(long long* arr, int n) {
    for (int i = 0; i < n - 1; i++)
        if (arr[i] > arr[i + 1])
            throw runtime_error("Array is not sorted!");
}

void add_to_file(const unsigned long long* sums, int n, int type, ofstream& file) {
    file << type << ';' << n << ';' << sums[0] << ';' << sums[1] << '\n';
}

int main() {
    ofstream file("comb.csv");
    file << "order;size;counting_ns;radix_ns\n";
    int array_lengths[] = { 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000};
    int array_order[] = { 1, 100, 10000};
    for (int i = 0; i < 3; i++) {
        int m = array_order[i];
        for (int l = 0; l < 10; l++) {
            int n = array_lengths[l];
            long long* arr  = new long long[n];
            long long* arr2 = new long long[n];
            unsigned long long sums[2] = { 0 };
            for (int j = 0; j < N; j++) {
                average_case(arr, n, m);
                copy_array(arr2, arr, n);
                sums[0] += counting_sort(arr, n, m);
                sums[1] += radix_sort(arr2, n, m);
                is_sorted(arr, n);
                is_sorted(arr2, n);
            }
            sums[0] /= N;
            sums[1] /= N;
            add_to_file(sums, n, m, file);
            delete[] arr;
            delete[] arr2;
        }
    }
    file.close();
    return 0;
}
