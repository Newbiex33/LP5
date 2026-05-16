#include <iostream>
#include <omp.h>
#include <stack>
#include <vector>

using namespace std;

const int MAX = 100000; // Graph Declaration
vector<int> graph[MAX]; // Stores adjacency list.
bool visited[MAX];      // Tracks visited nodes.

void dfs(int node) { // Starts DFS traversal.
  stack<int> s;
  s.push(node); // Push starting node.

  while (!s.empty()) {
    int curr_node = s.top(); // Take top element.
    s.pop();

    if (!visited[curr_node]) {   // Check if not visited.
      visited[curr_node] = true; // Mark as visited.

      if (visited[curr_node]) { // Print node if visited.
        cout << curr_node << " ";
      }

#pragma omp parallel for // Processes adjacent nodes in parallel.
      for (int i = 0; i < graph[curr_node].size();
           i++) { // Traverse all neighbors.
        int adj_node = graph[curr_node][i];
        if (!visited[adj_node]) { // Check if not visited. Push neighbor for DFS
                                  // traversal.
          s.push(adj_node);
        }
      }
    }
  }
}

int main() {
  int n, m, start_node;
  cout << "Enter No of Node,Edges,and start node:";
  cin >> n >> m >> start_node;

  cout << "Enter Pair of edges:";
  for (int i = 0; i < m; i++) {
    int u, v;

    cin >> u >> v;
    graph[u].push_back(v); // Undirected Graph.
    graph[v].push_back(u);
  }

#pragma omp parallel for // Initialize visited array in parallel.
  for (int i = 0; i < n; i++) {
    visited[i] = false; // Mark all nodes as unvisited.
  }

  double start = omp_get_wtime();
  dfs(start_node);
  double end = omp_get_wtime();

  cout << "\nExecution Time: " << (end - start) << " seconds\n";

  return 0;
}

// g++ -fopenmp HPC2A.cpp -o hpc2a
// ./hpc2a

// Enter No of Node,Edges,and start node: 5 4 0
// Enter Pair of edges: 0 1
// 0 2
// 1 3
// 1 4
// 0 2 1 3 4
// Execution Time: 0.000207901 seconds