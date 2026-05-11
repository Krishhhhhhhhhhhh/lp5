#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

const int MAXN = 100005;
vector<int> adj[MAXN];
bool visited[MAXN];

// ✅ Parallel BFS (level-synchronous)
void parallel_bfs(int start, int n) {
    vector<int> frontier, next_frontier;

    for (int i = 0; i < n; i++) visited[i] = false;

    visited[start] = true;
    frontier.push_back(start);

    while (!frontier.empty()) {
        next_frontier.clear();

        #pragma omp parallel for
        for (int i = 0; i < frontier.size(); i++) {
            int u = frontier[i];
            cout << u << " ";

            for (int v : adj[u]) {
                if (!visited[v]) {
                    #pragma omp critical
                    {
                        if (!visited[v]) {
                            visited[v] = true;
                            next_frontier.push_back(v);
                        }
                    }
                }
            }
        }

        frontier = next_frontier;
    }
    cout << endl;
}

// ✅ Parallel DFS using OpenMP tasks
void dfs_task(int u) {
    cout << u << " ";
     #pragma omp critical

    for (int v : adj[u]) {
        if (!visited[v]) {
            #pragma omp critical
            {
                if (visited[v]) continue;
                visited[v] = true;
            }

            #pragma omp task
            dfs_task(v);
        }
    }
}

void parallel_dfs(int start, int n) {
    for (int i = 0; i < n; i++) visited[i] = false;

    #pragma omp parallel
    {
        #pragma omp single
        {
            visited[start] = true;
            dfs_task(start);
        }
    }
    cout << endl;
}

int main() {
    int n, m;
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int start;
    cin >> start;

    cout << "Parallel BFS: ";
    parallel_bfs(start, n);

    cout << "Parallel DFS: ";
    parallel_dfs(start, n);

    return 0;
}