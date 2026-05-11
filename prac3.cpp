#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter elements: ";
    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    int minval = arr[0];
    int maxval = arr[0];
    int sum = 0;

    double start = omp_get_wtime();

    #pragma omp parallel for reduction(min:minval) reduction(max:maxval) reduction(+:sum)
    for(int i = 0; i < n; i++){
        if(arr[i] < minval) minval = arr[i];
        if(arr[i] > maxval) maxval = arr[i];
        sum += arr[i];
    }

    double avg = (double)sum / n;

    double end = omp_get_wtime();

    cout << "\nMinimum value: " << minval << endl;
    cout << "Maximum value: " << maxval << endl;
    cout << "Sum: " << sum << endl;
    cout << "Average: " << avg << endl;
    cout << "Execution time: " << end - start << " seconds" << endl;

    return 0;
}