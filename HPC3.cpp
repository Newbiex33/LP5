#include <climits> // Library for INT_MAX and INT_MIN.
#include <iostream>
#include <omp.h> // Library for OpenMP parallel processing.
using namespace std;

void min_reduction(
    int arr[], int n) { // Initializes min_value to largest possible int value.
  int min_value = INT_MAX;
#pragma omp parallel for reduction(                                            \
        min : min_value) // Ensures each thread finds local minimum & combine
                         // them.
  for (int i = 0; i < n; i++) {
    if (arr[i] < min_value) {
      min_value = arr[i];
    }
  }
  cout << "Minimum value: " << min_value << endl;
}

void max_reduction(
    int arr[], int n) { // Initializes max_value to smallest possible int value.
  int max_value = INT_MIN;
#pragma omp parallel for reduction(                                            \
        max : max_value) // Ensures each thread finds local maximum & combine
                         // them.
  for (int i = 0; i < n; i++) {
    if (arr[i] > max_value) {
      max_value = arr[i];
    }
  }
  cout << "Maximum value: " << max_value << endl;
}

void sum_reduction(int arr[], int n) { // Initializes sum to 0.
  int sum = 0;
#pragma omp parallel for reduction(                                            \
        + : sum) // Ensures each thread finds local sum & combine them.
  for (int i = 0; i < n; i++) {
    sum += arr[i];
  }
  cout << "Sum: " << sum << endl;
}

void average_reduction(int arr[], int n) { // Initializes sum to 0.
  int sum = 0;
#pragma omp parallel for reduction(                                            \
        + : sum) // Ensures each thread finds local sum & combine them.
  for (int i = 0; i < n; i++) {
    sum += arr[i];
  }
  cout << "Average: " << (double)sum / n << endl;
}

int main() {
  int *arr, n;
  cout << "\n enter total no of elements=>"; // takes input from user.
  cin >> n;
  arr = new int[n]; // Creates array dynamically.
  cout << "\n enter elements=>";
  for (int i = 0; i < n; i++) {
    cin >> arr[i];
  }

  min_reduction(arr, n);
  max_reduction(arr, n);
  sum_reduction(arr, n);
  average_reduction(arr, n);
}

//  enter total no of elements=> 4

//  enter elements=> 10 3 20 5
// Minimum value: 3
// Maximum value: 20
// Sum: 38
// Average: 9.5

// g++ -fopenmp HPC3.cpp -o hpc3
// ./hpc3