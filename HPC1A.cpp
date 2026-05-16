#include <iostream>
#include <omp.h>
#include <queue>
#include <stdlib.h>
using namespace std;

class node {
public:
  node *left, *right;
  int data;
};

// Class Declaration Contains: insert() , bfs()
class Breadthfs {
public:
  node *insert(node *, int);
  void bfs(node *);
};

// Insert node into binary tree.
node *insert(node *root, int data) {
  // If root is NULL: create first node.
  if (!root) {
    root = new node;
    root->left = NULL; // No children initially.
    root->right = NULL;
    root->data = data;
    return root; // Returns created node.
  }

  queue<node *> q; // Queue stores nodes level-wise.
  q.push(root);

  while (!q.empty()) // Continue until queue becomes empty.
  {
    node *temp = q.front();
    q.pop(); // Take node from queue.

    // If left child empty: insert new node.
    if (temp->left == NULL) {
      temp->left = new node;
      temp->left->left = NULL;
      temp->left->right = NULL;
      temp->left->data = data;
      return root;
    }

    // If child exists: push into queue for future traversal.
    else {
      q.push(temp->left);
    }

    // same for right child
    if (temp->right == NULL) {
      temp->right = new node;
      temp->right->left = NULL;
      temp->right->right = NULL;
      temp->right->data = data;
      return root;
    }

    else {
      q.push(temp->right);
    }
  }
}

void bfs(node *head) {
  queue<node *> q;
  q.push(head);
  // Start traversal from root.

  int qSize;

  while (!q.empty()) {
    qSize = q.size(); // number of nodes at current level.

#pragma omp                                                                    \
    parallel for // // imp Loop iterations divided among multiple threads.
    {
      for (int i = 0; i < qSize; i++) {
        node *currNode;

#pragma omp critical
        currNode = q.front();
        q.pop();
        cout << "\t" << currNode->data;
      }

#pragma omp critical // Only one thread allowed at a time. avoids causes race
                     // condition
      {
        if (currNode->left)
          q.push(currNode->left);
        if (currNode->right)
          q.push(currNode->right);
      }
    }
  }
}

int main() {

  node *root = NULL; // empty tree
  int data;
  char ans;

  do {
    cout << "\n enter data=>";
    cin >> data;

    root = insert(root, data);

    cout << "do you want insert one more node?";
    cin >> ans;

  } while (ans == 'y' || ans == 'Y');

  double start = omp_get_wtime();
  bfs(root);
  double end = omp_get_wtime();

  cout << "\nExecution Time: " << (end - start) << " seconds\n";

  return 0;
}

// sudo apt update

// Install compiler:

// sudo apt install g++

// Check version:

// g++ --version
// Step 2 — Compile BFS Program

// Compile:

// g++ -fopenmp HPC1A.cpp -o bfs

// Run:

// ./bfs

//  enter data=> 3
// do you want insert one more node? y

//  enter data=> 10
// do you want insert one more node? y

//  enter data=> 5
// do you want insert one more node? y

//  enter data=> 4
// do you want insert one more node? n
//         3       10      5       4

// # Install g++ (if not already installed)
// sudo apt update
// sudo apt install g++
// # Compile
// g++ -fopenmp HPC1A.cpp -o bfs
// # Run
// ./bfs
// That's it — Ubuntu's g++ supports -fopenmp out of the box, no extra flags or
// libraries needed.

// For HPC2A.cpp on Ubuntu
// bash

// g++ -fopenmp HPC2A.cpp -o hpc2a
// ./hpc2a