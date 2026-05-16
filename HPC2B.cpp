#include <iostream>
#include <omp.h>
#include <stdlib.h>
using namespace std;

void merge(int a[], int i1, int j1, int i2,
           int j2); // Used to merge sorted subarrays.

void mergesort_parallel(int a[], int i,
                        int j) { // Recursive parallel merge sort
  int mid;
  if (i < j) { // continue only if more than one element exists.
    mid = (i + j) / 2;

#pragma omp parallel sections
    {
#pragma omp section
      mergesort_parallel(a, i, mid); // Sorts first half in parallel.

#pragma omp section
      mergesort_parallel(a, mid + 1, j); // Sorts second half in parallel.
    }

    merge(a, i, mid, mid + 1, j); // Merges sorted halves.
  }
}

void mergesort_sequential(int a[], int i, int j) {
  int mid;
  if (i < j) {
    mid = (i + j) / 2;
    mergesort_sequential(a, i, mid);     // Sorts first half sequentially.
    mergesort_sequential(a, mid + 1, j); // Sorts second half sequentially.
    merge(a, i, mid, mid + 1, j);        // Merges sorted halves.
  }
}

void merge(int a[], int i1, int j1, int i2,
           int j2) { // Merges two sorted subarrays.
  int temp[1000];    // Temporary array to store merged result.
  int i = i1, j = i2, k = 0;

  while (i <= j1 &&
         j <= j2) { // Compare elements from both subarrays and merge.
    if (a[i] < a[j])
      temp[k++] = a[i++];
    else
      temp[k++] = a[j++];
  }

  while (i <= j1) // Copy remaining elements from first subarray.
    temp[k++] = a[i++];

  while (j <= j2) // Copy remaining elements from second subarray.
    temp[k++] = a[j++];

  for (i = i1, j = 0; i <= j2;
       i++, j++) // Copy merged elements back to original array.
    a[i] = temp[j];
}

int main() {
  int *a, *b, n;
  cout << "\nEnter total number of elements => ";
  cin >> n;

  a = new int[n];
  b = new int[n];

  cout << "\nEnter elements => ";
  for (int i = 0; i < n; i++) {
    cin >> a[i];
    b[i] = a[i];
  }

  double start, end;

  start = omp_get_wtime();
  mergesort_sequential(b, 0, n - 1); // start timer for sequential execution.
  end = omp_get_wtime();
  cout << "\nSequential Merge Sort Time: " << end - start << " seconds";

  start = omp_get_wtime();
  mergesort_parallel(a, 0, n - 1); // start timer for parallel execution.
  end = omp_get_wtime();
  cout << "\nParallel Merge Sort Time: " << end - start << " seconds";

  cout << "\n\nSorted array is => ";
  for (int i = 0; i < n; i++)
    cout << a[i] << " ";

  cout << endl;
  return 0;
}

// Enter total number of elements => 4

// Enter elements => 10 5 2 68

// Sequential Merge Sort Time: 9.53674e-07 seconds
// Parallel Merge Sort Time: 0.000288963 seconds

// Sorted array is => 2 5 10 68

// g++ -fopenmp HPC2B.cpp -o hpc2b
// ./hpc2b