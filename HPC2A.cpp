#include <ctime>
#include <iostream>
#include <omp.h>
#include <stdlib.h>
using namespace std;

void bubble(int *, int); // sorting
void swap(int &, int &); // swap elements

void bubble(int *a, int n) // takes array and size
{
  for (int i = 0; i < n; i++) {
    int first = i % 2; // check i is odd or even

#pragma omp parallel for shared(                                               \
        a, first) // Loop iterations divided among threads.
    for (int j = first; j < n - 1;
         j += 2) // j increment by 2 to avoid swapping same pair twice.
    {
      if (a[j] >
          a[j + 1]) // swap if element at j is greater than element at j+1
      {
        swap(a[j], a[j + 1]);
      }
    }
  }
}

void swap(int &a, int &b) {

  int test;
  test = a;
  a = b;
  b = test;
}

int main() {
  int *a, *b, n;
  cout << "\nEnter total number of elements => ";
  cin >> n;

  a = new int[n]; // Creates arrays dynamically.
  b = new int[n];

  cout << "\nEnter elements => ";
  for (int i = 0; i < n; i++) {
    cin >> a[i];
    b[i] = a[i];
  }

  double start, end;

  start = omp_get_wtime();              // Start timer for sequential execution.
  for (int i = 0; i < n; i++)           // Outer loop for passes.
    for (int j = 0; j < n - i - 1; j++) // Inner loop for comparisons.
      if (b[j] >
          b[j + 1]) // Swap if element at j is greater than element at j+1.
        swap(b[j], b[j + 1]);
  end = omp_get_wtime(); // Stop timer for sequential execution.
  cout << "\nSequential Bubble Sort Time: " << end - start << " seconds";

  start = omp_get_wtime();
  bubble(a, n);
  end = omp_get_wtime();
  cout << "\nParallel Bubble Sort Time: " << end - start << " seconds";

  cout << "\n\nSorted array is => ";
  for (int i = 0; i < n; i++)
    cout << a[i] << " ";

  cout << endl;
  return 0;
}

// Enter total number of elements => 4

// Enter elements => 10 4 2 68

// Sequential Bubble Sort Time: 9.53674e-07 seconds
// Parallel Bubble Sort Time: 0.000561953 seconds

// Sorted array is => 2 4 10 68

// g++ -fopenmp HPC2A.cpp -o hpc2a
// ./hpc2a