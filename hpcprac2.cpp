#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

// ⚠️ Bubble sort (parallel here is NOT logically ideal, but kept as in your design)
void bubble(int a[], int n)
{
    for(int i = 0; i < n; i++)
    {
        #pragma omp parallel for
        for(int j = 0; j < n - i - 1; j++)
        {
            if(a[j] > a[j + 1])
            {
                #pragma omp critical
                swap(a[j], a[j + 1]);
            }
        }
    }
}

// Merge function (correct)
void merge(int a[], int l, int m, int r)
{
    vector<int> t;
    int i = l, j = m + 1;

    while(i <= m && j <= r)
    {
        if(a[i] < a[j]) t.push_back(a[i++]);
        else t.push_back(a[j++]);
    }

    while(i <= m) t.push_back(a[i++]);
    while(j <= r) t.push_back(a[j++]);

    for(int k = l; k <= r; k++)
        a[k] = t[k - l];
}

// Parallel Merge Sort
void mergesort(int a[], int l, int r)
{
    if(l >= r) return;

    int m = (l + r) / 2;

    #pragma omp parallel sections
    {
        #pragma omp section
        mergesort(a, l, m);

        #pragma omp section
        mergesort(a, m + 1, r);
    }

    merge(a, l, m, r);
}

int main()
{
    int a[] = {9, 5, 1, 4, 3};
    int b[] = {9, 5, 1, 4, 3};

    int n = 5;
    double s, e;

    s = omp_get_wtime();
    bubble(a, n);
    e = omp_get_wtime();

    cout << "Bubble Sort: ";
    for(int i = 0; i < n; i++) cout << a[i] << " ";
    cout << "\nTime: " << e - s << "\n";

    s = omp_get_wtime();
    mergesort(b, 0, n - 1);
    e = omp_get_wtime();

    cout << "\nMerge Sort: ";
    for(int i = 0; i < n; i++) cout << b[i] << " ";
    cout << "\nTime: " << e - s << "\n";

    return 0;
}