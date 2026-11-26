// Compilar: clang++ -O2 -std=c++17 sorts.cpp -o sorts
// Ejecutar: ./sorts   -> genera resultados.csv (abrir en Excel / Sheets)
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <iostream>
#include <new>
#include <random>
#include <vector>
using namespace std;
using Clock = chrono::steady_clock;
typedef vector<int> V;

void insertionSort(V& a) {
    for (size_t i = 1; i < a.size(); i++) {
        int k = a[i]; long j = (long)i - 1;
        while (j >= 0 && a[j] > k) { a[j + 1] = a[j]; j--; }
        a[j + 1] = k;
    }
}
void selectionSort(V& a) {
    for (size_t i = 0; i + 1 < a.size(); i++) {
        size_t m = i;
        for (size_t j = i + 1; j < a.size(); j++) if (a[j] < a[m]) m = j;
        swap(a[i], a[m]);
    }
}
void bubbleSort(V& a) {
    for (size_t i = 0; i + 1 < a.size(); i++) {
        bool sw = false;
        for (size_t j = 0; j + 1 < a.size() - i; j++)
            if (a[j] > a[j + 1]) { swap(a[j], a[j + 1]); sw = true; }
        if (!sw) break;
    }
}
void msort(V& a, V& t, size_t l, size_t r) {
    if (r - l < 2) return;
    size_t m = (l + r) / 2;
    msort(a, t, l, m); msort(a, t, m, r);
    merge(a.begin() + l, a.begin() + m, a.begin() + m, a.begin() + r, t.begin() + l);
    copy(t.begin() + l, t.begin() + r, a.begin() + l);
}
void mergeSort(V& a) { V t(a.size()); msort(a, t, 0, a.size()); }
void sift(V& a, size_t n, size_t i) {
    for (;;) {
        size_t l = 2 * i + 1, r = l + 1, m = i;
        if (l < n && a[l] > a[m]) m = l;
        if (r < n && a[r] > a[m]) m = r;
        if (m == i) return;
        swap(a[i], a[m]); i = m;
    }
}
void heapSort(V& a) {
    size_t n = a.size();
    for (size_t i = n / 2; i-- > 0;) sift(a, n, i);
    for (size_t e = n; e-- > 1;) { swap(a[0], a[e]); sift(a, e, 0); }
}
void qsortRec(V& a, long lo, long hi) {
    while (lo < hi) {
        long mid = lo + (hi - lo) / 2;  // mediana de 3
        if (a[mid] < a[lo]) swap(a[mid], a[lo]);
        if (a[hi] < a[lo]) swap(a[hi], a[lo]);
        if (a[hi] < a[mid]) swap(a[hi], a[mid]);
        int p = a[mid]; long i = lo, j = hi;
        while (i <= j) {
            while (a[i] < p) i++;
            while (a[j] > p) j--;
            if (i <= j) swap(a[i++], a[j--]);
        }
        // recursion en la parte chica, iteracion en la grande (pila O(log n))
        if (j - lo < hi - i) { qsortRec(a, lo, j); lo = i; }
        else { qsortRec(a, i, hi); hi = j; }
    }
}
void quickSort(V& a) { if (!a.empty()) qsortRec(a, 0, (long)a.size() - 1); }

struct Algo { const char* name; void (*fn)(V&); bool quadratic; };

int main() {
    long rounds, quadLimit;
    size_t n0 = 10;
    cout << "Numero de iteraciones n (el tamano se duplica en cada una, empieza en 10): ";
    cin >> rounds;
    cout << "Tamano maximo para los O(n^2) (Insertion/Selection/Bubble; ej. 200000): ";
    cin >> quadLimit;

    Algo algos[] = {{"Insertion", insertionSort, true}, {"Selection", selectionSort, true},
                    {"Bubble", bubbleSort, true},       {"Merge", mergeSort, false},
                    {"Heap", heapSort, false},          {"Quick", quickSort, false}};
    FILE* f = fopen("resultados.csv", "w");
    fprintf(f, "iteracion,n,algoritmo,segundos\n");
    mt19937 rng(42);
    size_t n = n0;
    for (long it = 1; it <= rounds; it++, n *= 2) {
        try {
            V base(n);
            for (auto& x : base) x = (int)rng();
            for (auto& al : algos) {
                if (al.quadratic && (long)n > quadLimit) continue;
                V a = base;
                auto t0 = Clock::now();
                al.fn(a);
                double s = chrono::duration<double>(Clock::now() - t0).count();
                if (!is_sorted(a.begin(), a.end())) fprintf(stderr, "ERROR %s\n", al.name);
                fprintf(f, "%ld,%zu,%s,%.6f\n", it, n, al.name, s);
                fflush(f);  // guarda aunque se crashee
                printf("it %ld n=%zu %-9s %.6f s\n", it, n, al.name, s);
            }
        } catch (const bad_alloc&) {
            printf("Sin memoria en n=%zu. Fin.\n", n);
            break;
        }
    }
    fclose(f);
}
