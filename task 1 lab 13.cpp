#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <map>
using namespace std;

struct Student {
    int id;
    int marks;
};

void printRecords(const Student* a, int n, const char* title) {
    cout << title << " (" << n << " records)\n";
    for (int i = 0; i < n; i++)
        cout << "  [" << setw(2) << i << "] ID=" << setw(4) << a[i].id
        << "  Marks=" << setw(4) << a[i].marks << "\n";
}

void printCount(const int* count, int k, int minVal, bool nonZeroOnly) {
    int shown = 0;
    cout << "  (format  marks:count)\n";
    for (int i = 0; i < k; i++) {
        if (nonZeroOnly && count[i] == 0) continue;
        cout << setw(5) << i + minVal << ":" << left << setw(3) << count[i] << right
            << ((++shown % 8 == 0) ? "\n" : " ");
    }
    if (shown % 8 != 0) cout << "\n";
}

void countingSort(Student* a, int n, bool verbose = false) {
    if (n <= 1) return;

    int minVal = a[0].marks, maxVal = a[0].marks;
    for (int i = 1; i < n; i++) {
        if (a[i].marks < minVal) minVal = a[i].marks;
        if (a[i].marks > maxVal) maxVal = a[i].marks;
    }
    long long kLong = (long long)maxVal - minVal + 1;
    int k = (int)kLong;

    if (kLong > 10LL * n)
        cout << "  WARNING: range k = " << kLong << " is much larger than n = " << n
        << ". Counting sort wastes memory here (O(n + k)).\n";

    int* count = new int[k]();
    Student* output = new Student[n];

    for (int i = 0; i < n; i++) count[a[i].marks - minVal]++;

    if (verbose) {
        cout << "\ncount[] BEFORE prefix sums (non-zero entries only):\n";
        printCount(count, k, minVal, true);
    }

    for (int i = 1; i < k; i++) count[i] += count[i - 1];

    if (verbose) {
        cout << "\ncount[] AFTER prefix sums (all " << k << " entries):\n";
        printCount(count, k, minVal, false);
    }

    for (int i = n - 1; i >= 0; i--)
        output[--count[a[i].marks - minVal]] = a[i];

    for (int i = 0; i < n; i++) a[i] = output[i];

    delete[] count;
    delete[] output;
}

void insertionSort(Student* a, int n) {
    for (int i = 1; i < n; i++) {
        Student key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].marks > key.marks) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

bool isSortedByMarks(const Student* a, int n) {
    for (int i = 1; i < n; i++)
        if (a[i - 1].marks > a[i].marks) return false;
    return true;
}

bool isStable(const Student* original, const Student* sorted, int n) {
    map<int, int> pos;
    for (int i = 0; i < n; i++) pos[original[i].id] = i;
    for (int i = 1; i < n; i++)
        if (sorted[i - 1].marks == sorted[i].marks &&
            pos[sorted[i - 1].id] > pos[sorted[i].id])
            return false;
    return true;
}

void report(const char* name, bool ok) {
    cout << "  " << left << setw(42) << name << (ok ? "PASS" : "FAIL") << right << "\n";
}

void demoSort() {
    cout << "================ MAIN DEMO: 24 RECORDS ================\n";
    const int N = 24;
    int marks[N] = { 75, -50, 42, 75, 150, -10, 75, 0, 42, 99, 75, -50,
                    120, 75, -25, 0, 88, 150, -10, 63, 75, 12, 42, -3 };
    Student a[N], original[N];
    for (int i = 0; i < N; i++) {
        a[i].id = 101 + i;
        a[i].marks = marks[i];
        original[i] = a[i];
    }

    printRecords(a, N, "INPUT");
    countingSort(a, N, true);
    cout << "\n";
    printRecords(a, N, "SORTED OUTPUT");

    cout << "\nSTABILITY TEST (students with marks = 75):\n  Input order : ";
    for (int i = 0; i < N; i++) if (original[i].marks == 75) cout << original[i].id << " ";
    cout << "\n  Output order: ";
    for (int i = 0; i < N; i++) if (a[i].marks == 75) cout << a[i].id << " ";
    cout << "\n";
    report("Sorted ascending by marks:", isSortedByMarks(a, N));
    report("Equal-marks ID order preserved (stable):", isStable(original, a, N));
}

void edgeCases() {
    cout << "\n================ EDGE CASES ================\n";

    Student* empty = nullptr;
    countingSort(empty, 0);
    report("Empty array (no crash):", true);

    Student one[1] = { {1, -7} };
    countingSort(one, 1);
    report("Single element:", one[0].id == 1 && one[0].marks == -7);

    Student same[6], sameOrig[6];
    for (int i = 0; i < 6; i++) { same[i] = { 200 + i, 40 }; sameOrig[i] = same[i]; }
    countingSort(same, 6);
    report("All elements equal (order unchanged):", isStable(sameOrig, same, 6));

    cout << "  Very large range (-1,000,000 to +1,000,000):\n";
    Student big[8] = { {1, 1000000}, {2, -1000000}, {3, 0}, {4, 5}, {5, -1000000},
                      {6, 999999}, {7, -3}, {8, 5} };
    Student bigOrig[8];
    for (int i = 0; i < 8; i++) bigOrig[i] = big[i];
    countingSort(big, 8);
    report("Large range sorted and stable:", isSortedByMarks(big, 8) && isStable(bigOrig, big, 8));
}

double timeSort(int n, bool useCounting, const Student* src) {
    Student* work = new Student[n];
    int reps = useCounting ? max(1, 2000000 / n) : (n <= 1000 ? 20 : 1);
    clock_t t0 = clock();
    for (int r = 0; r < reps; r++) {
        for (int i = 0; i < n; i++) work[i] = src[i];
        if (useCounting) countingSort(work, n); else insertionSort(work, n);
    }
    double ms = 1000.0 * (clock() - t0) / CLOCKS_PER_SEC / reps;
    delete[] work;
    return ms;
}

void benchmark() {
    cout << "\n================ BENCHMARK (marks in [-50,150]) ================\n";
    cout << "  " << setw(9) << "n" << setw(18) << "Counting (ms)" << setw(18)
        << "Insertion (ms)" << setw(12) << "Speed-up" << "\n";
    srand(42);
    int sizes[3] = { 1000, 10000, 100000 };
    for (int s = 0; s < 3; s++) {
        int n = sizes[s];
        Student* data = new Student[n];
        for (int i = 0; i < n; i++) { data[i].id = i; data[i].marks = rand() % 201 - 50; }

        double tc = timeSort(n, true, data);
        double ti = timeSort(n, false, data);

        Student* chk = new Student[n];
        for (int i = 0; i < n; i++) chk[i] = data[i];
        countingSort(chk, n);
        bool ok = isSortedByMarks(chk, n) && isStable(data, chk, n);

        cout << "  " << setw(9) << n << setw(18) << fixed << setprecision(4) << tc
            << setw(18) << setprecision(3) << ti << setw(11) << setprecision(1)
            << ti / tc << "x   " << (ok ? "PASS" : "FAIL") << "\n";
        delete[] data;
        delete[] chk;
    }
}

int main() {
    demoSort();
    edgeCases();
    benchmark();
    return 0;
}
