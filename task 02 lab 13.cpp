#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cstdint>
#include <algorithm>
#include <string>
using namespace std;

int passesBase10 = 0;

void printArr(const long long* a, int n, const char* label) {
    cout << "  " << label << ": ";
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << "\n";
}

void countingByDigit(long long* arr, int n, long long exp, int base) {
    int* count = new int[base]();
    long long* output = new long long[n];
    for (int i = 0; i < n; i++) count[(arr[i] / exp) % base]++;
    for (int i = 1; i < base; i++) count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; i--) output[--count[(arr[i] / exp) % base]] = arr[i];
    for (int i = 0; i < n; i++) arr[i] = output[i];
    delete[] count;
    delete[] output;
}

void radixNonNegative(long long* arr, int n, bool verbose) {
    if (n <= 1) return;
    long long mx = *max_element(arr, arr + n);
    for (long long exp = 1; mx / exp > 0; exp *= 10) {
        countingByDigit(arr, n, exp, 10);
        passesBase10++;
        if (verbose) {
            cout << "  pass exp=" << setw(4) << exp << " : ";
            for (int i = 0; i < n; i++) cout << arr[i] << " ";
            cout << "\n";
        }
    }
}

void radixSortBase10(int* a, int n, bool verbose = false) {
    long long* neg = new long long[n];
    long long* pos = new long long[n];
    int nn = 0, np = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] < 0) neg[nn++] = -(long long)a[i];
        else pos[np++] = a[i];
    }
    if (verbose && nn > 0) cout << " Negatives (sorting absolute values):\n";
    radixNonNegative(neg, nn, verbose);
    if (verbose && np > 0) cout << " Non-negatives:\n";
    radixNonNegative(pos, np, verbose);

    int idx = 0;
    for (int i = nn - 1; i >= 0; i--) a[idx++] = (int)(-neg[i]);
    for (int i = 0; i < np; i++) a[idx++] = (int)pos[i];
    delete[] neg;
    delete[] pos;
}

void radixSortBase256(int* a, int n) {
    if (n <= 1) return;
    uint32_t* cur = new uint32_t[n];
    uint32_t* tmp = new uint32_t[n];
    for (int i = 0; i < n; i++) cur[i] = (uint32_t)a[i] ^ 0x80000000u;

    for (int shift = 0; shift < 32; shift += 8) {
        int count[256] = { 0 };
        for (int i = 0; i < n; i++) count[(cur[i] >> shift) & 255]++;
        for (int i = 1; i < 256; i++) count[i] += count[i - 1];
        for (int i = n - 1; i >= 0; i--) tmp[--count[(cur[i] >> shift) & 255]] = cur[i];
        swap(cur, tmp);
    }
    for (int i = 0; i < n; i++) a[i] = (int)(cur[i] ^ 0x80000000u);
    delete[] cur;
    delete[] tmp;
}

int partitionQS(int* a, int lo, int hi) {
    int mid = lo + (hi - lo) / 2;
    if (a[mid] < a[lo]) swap(a[mid], a[lo]);
    if (a[hi] < a[lo]) swap(a[hi], a[lo]);
    if (a[hi] < a[mid]) swap(a[hi], a[mid]);
    swap(a[mid], a[hi - 1]);
    int pivot = a[hi - 1], i = lo, j = hi - 1;
    for (;;) {
        while (a[++i] < pivot) {}
        while (a[--j] > pivot) {}
        if (i >= j) break;
        swap(a[i], a[j]);
    }
    swap(a[i], a[hi - 1]);
    return i;
}

void quickSort(int* a, int lo, int hi) {
    if (hi - lo < 10) {
        for (int i = lo + 1; i <= hi; i++) {
            int key = a[i], j = i - 1;
            while (j >= lo && a[j] > key) { a[j + 1] = a[j]; j--; }
            a[j + 1] = key;
        }
        return;
    }
    int p = partitionQS(a, lo, hi);
    quickSort(a, lo, p - 1);
    quickSort(a, p + 1, hi);
}

bool isSorted(const int* a, int n) {
    for (int i = 1; i < n; i++) if (a[i - 1] > a[i]) return false;
    return true;
}

struct Date { int d, m, y; };

bool isSorted(const Date* a, int n) {
    for (int i = 1; i < n; i++) {
        if (a[i - 1].y != a[i].y) { if (a[i - 1].y > a[i].y) return false; }
        else if (a[i - 1].m != a[i].m) { if (a[i - 1].m > a[i].m) return false; }
        else if (a[i - 1].d > a[i].d) return false;
    }
    return true;
}

int keyOf(const Date& x, int field) { return field == 0 ? x.d : (field == 1 ? x.m : x.y); }

void countingByField(Date* a, int n, int field) {
    int mn = keyOf(a[0], field), mx = mn;
    for (int i = 1; i < n; i++) { mn = min(mn, keyOf(a[i], field)); mx = max(mx, keyOf(a[i], field)); }
    int k = mx - mn + 1;
    int* count = new int[k]();
    Date* out = new Date[n];
    for (int i = 0; i < n; i++) count[keyOf(a[i], field) - mn]++;
    for (int i = 1; i < k; i++) count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; i--) out[--count[keyOf(a[i], field) - mn]] = a[i];
    for (int i = 0; i < n; i++) a[i] = out[i];
    delete[] count;
    delete[] out;
}

void sortDates(Date* a, int n) {
    if (n <= 1) return;
    countingByField(a, n, 0);
    countingByField(a, n, 1);
    countingByField(a, n, 2);
}

void printDates(const Date* a, int n, const char* title) {
    cout << title << "\n";
    for (int i = 0; i < n; i++)
        cout << "  " << setfill('0') << setw(2) << a[i].d << "/" << setw(2) << a[i].m << "/"
        << setw(4) << a[i].y << setfill(' ') << ((i % 5 == 4 || i == n - 1) ? "\n" : "   ");
}

void report(const char* name, bool ok) {
    cout << "  " << left << setw(52) << name << (ok ? "PASS" : "FAIL") << right << "\n";
}

int randInt32() {
    return (int)(((uint32_t)rand() << 17) ^ ((uint32_t)rand() << 8) ^ (uint32_t)rand());
}

void testBase10NonNegative() {
    cout << "================ TEST 1: BASE-10 RADIX SORT (NON-NEGATIVE) ================\n";
    int a[8] = { 170, 45, 75, 90, 802, 24, 2, 66 };
    cout << "  Input: ";
    for (int x : a) cout << x << " ";
    cout << "\n";
    passesBase10 = 0;
    radixSortBase10(a, 8, true);
    cout << "  Result: ";
    for (int x : a) cout << x << " ";
    cout << "\n";
    report("Base-10 non-negative sorted:", isSorted(a, 8));
}

void testNegatives() {
    cout << "\n================ TEST 2: NEGATIVE NUMBERS ================\n";
    int a[9] = { 170, -45, 75, -90, 802, 24, -2, 66, 0 };
    int b[9];
    copy(a, a + 9, b);
    cout << "  Input: ";
    for (int x : a) cout << x << " ";
    cout << "\n";
    radixSortBase10(a, 9, true);
    cout << "  Base-10 result : ";
    for (int x : a) cout << x << " ";
    cout << "\n";
    radixSortBase256(b, 9);
    cout << "  Base-256 result: ";
    for (int x : b) cout << x << " ";
    cout << "\n";
    report("Base-10 with negatives sorted:", isSorted(a, 9));
    report("Base-256 with negatives sorted:", isSorted(b, 9));
    report("Base-10 and base-256 agree:", equal(a, a + 9, b));
}

void testEdgeCases() {
    cout << "\n================ TEST 3: EDGE CASES ================\n";
    int e1[1] = { 5 };
    radixSortBase10(e1, 0);
    radixSortBase256(e1, 0);
    report("Empty array (no crash):", true);
    int one[1] = { -9 };
    radixSortBase10(one, 1);
    report("Single element:", one[0] == -9);
    int ex[6] = { 2147483647, -2147483647 - 1, 0, -1, 1, 2147483647 };
    int ex2[6];
    copy(ex, ex + 6, ex2);
    radixSortBase10(ex, 6);
    radixSortBase256(ex2, 6);
    report("INT_MIN / INT_MAX, base 10:", isSorted(ex, 6));
    report("INT_MIN / INT_MAX, base 256:", isSorted(ex2, 6));
    int dup[8] = { 5, 5, -5, -5, 0, 0, 5, -5 };
    radixSortBase10(dup, 8);
    report("Duplicates:", isSorted(dup, 8));
}

double timeIt(int type, const int* src, int n, int reps) {
    int* work = new int[n];
    clock_t t0 = clock();
    for (int r = 0; r < reps; r++) {
        copy(src, src + n, work);
        if (type == 0) radixSortBase10(work, n);
        else if (type == 1) radixSortBase256(work, n);
        else quickSort(work, 0, n - 1);
    }
    double ms = 1000.0 * (clock() - t0) / CLOCKS_PER_SEC / reps;
    delete[] work;
    return ms;
}

void testComparison() {
    cout << "\n================ TEST 4: COMPARISON, n = 100,000 RANDOM 32-BIT INTEGERS ================\n";
    const int n = 100000;
    int* data = new int[n];
    srand(7);
    for (int i = 0; i < n; i++) data[i] = randInt32();

    int* r10 = new int[n];
    int* r256 = new int[n];
    int* qs = new int[n];
    copy(data, data + n, r10);
    copy(data, data + n, r256);
    copy(data, data + n, qs);

    passesBase10 = 0;
    radixSortBase10(r10, n);
    int p10 = passesBase10;
    radixSortBase256(r256, n);
    quickSort(qs, 0, n - 1);

    report("Base-10 sorted:", isSorted(r10, n));
    report("Base-256 sorted:", isSorted(r256, n));
    report("Quick sort sorted:", isSorted(qs, n));
    report("All three outputs identical:", equal(r10, r10 + n, r256) && equal(r10, r10 + n, qs));

    double t10 = timeIt(0, data, n, 20);
    double t256 = timeIt(1, data, n, 20);
    double tqs = timeIt(2, data, n, 20);

    cout << "\n  " << left << setw(14) << "Algorithm" << setw(34) << "Passes" << setw(14)
        << "Time (ms)" << setw(24) << "Extra memory" << "\n" << right;
    cout << fixed << setprecision(3);
    cout << "  " << left << setw(14) << "Base 10" << setw(34)
        << (to_string(p10) + " (digit passes, both halves)") << setw(14) << t10
        << setw(24) << "count[10] + O(n)" << "\n";
    cout << "  " << setw(14) << "Base 256" << setw(34) << "4" << setw(14) << t256
        << setw(24) << "count[256] + O(n)" << "\n";
    cout << "  " << setw(14) << "Quick sort" << setw(34) << "n/a (~n log n compares)" << setw(14)
        << tqs << setw(24) << "O(log n) stack" << "\n" << right;
    delete[] data; delete[] r10; delete[] r256; delete[] qs;
}

void testDates() {
    cout << "\n================ TEST 5: MULTI-KEY DATE SORTING (DD/MM/YYYY) ================\n";
    Date a[16] = { {15, 8, 2024}, {3, 1, 2023}, {28, 2, 2024}, {15, 8, 2024}, {1, 12, 2021},
                  {31, 12, 2023}, {3, 1, 2023}, {9, 5, 2022}, {14, 8, 2024}, {25, 12, 2020},
                  {2, 2, 2024}, {20, 7, 2022}, {1, 1, 2025}, {10, 10, 2023}, {5, 5, 2022},
                  {29, 2, 2024} };
    printDates(a, 16, "  Unsorted dates:");
    sortDates(a, 16);
    printDates(a, 16, "\n  Sorted dates (day -> month -> year, each pass stable):");
    report("Dates sorted chronologically:", isSorted(a, 16));
    Date one[1] = { {7, 7, 2007} };
    sortDates(one, 1);
    report("Single date:", isSorted(one, 1));
}

int main() {
    testBase10NonNegative();
    testNegatives();
    testEdgeCases();
    testComparison();
    testDates();
    return 0;
}
