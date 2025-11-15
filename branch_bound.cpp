#include <iostream>
#include <vector>
#include <limits.h>
#include <algorithm>
#include <unordered_map>
#include <time.h>
#include <chrono>
#include <thread>

using namespace std;

class Graph {
    int V; // Number of vertices
    vector<vector<int>> adj; // Adjacency list
    vector<int> color; // Color assigned to each vertex

public:
    Graph(int V) {
        this->V = V;
        adj.resize(V);
        color.resize(V, -1); // Initially, all vertices are uncolored
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bool is_safe(int v, int c) {
        for (int i : adj[v]) {
            if (color[i] == c) {
                return false;
            }
        }
        return true;
    }

    // Tighter lower bound with DSATUR
    int computeBound() {
        int usedColors = 0;
        for (int c : color) {
            if (c != -1) {
                usedColors = max(usedColors, c + 1);
            }
        }

        vector<int> uncoloredVertices;
        for (int i = 0; i < V; ++i) {
            if (color[i] == -1) {
                uncoloredVertices.push_back(i);
            }
        }

        int maxDegreeUncolored = 0;
        for (int vertex : uncoloredVertices) {
            int uncoloredNeighbors = 0;
            for (int neighbor : adj[vertex]) {
                if (color[neighbor] == -1) {
                    ++uncoloredNeighbors;
                }
            }
            maxDegreeUncolored = max(maxDegreeUncolored, uncoloredNeighbors);
        }

        // Return tighter bound: used colors + max degree of uncolored vertices
        return usedColors + maxDegreeUncolored;
    }

    int BranchAndBound(int v, int k, int bound, int& bestSolution) {
        if (v == V) {
            int usedcolor = *std::max_element(color.begin(), color.end()) + 1;
            if (usedcolor < bestSolution) {
                bestSolution = usedcolor;
            }
            return bestSolution;
        }

        if (bound >= bestSolution) {
            return bestSolution;
        }

        // Try coloring with existing colors first
        for (int i = 1; i <= k; ++i) {
            if (is_safe(v, i)) {
                color[v] = i;
                int newBound = computeBound();
                bestSolution = BranchAndBound(v + 1, k, newBound, bestSolution);
            }
        }

        // Try introducing a new color
        if (k + 1 < bestSolution) {
            if (is_safe(v, k + 1)) {
                color[v] = k + 1;
                int newBound = computeBound();
                bestSolution = BranchAndBound(v + 1, k + 1, newBound, bestSolution);
            }
        }

        return bestSolution;
    }

    int graphColoring() {
        int bestSolution = this->V;
        int k = 1; // Start with 1 color
        int bound = computeBound(); // Initial bound
        return BranchAndBound(0, k, bound, bestSolution);
    }

    const vector<int>& getColor() const {
        return color;
    }
};

Graph genererGrapheAleatoire(int n, double p) {
    Graph graph(n);
    srand(time(0)); // Seed random number generator
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (rand() / double(RAND_MAX) < p) {
                graph.addEdge(i, j);
            }
        }
    }
    return graph;
}

void testerPlusieursGraphes() {
    vector<int> tailles = {500, 1000, 2000, 5000, 10000,15000,18000}; // Graph sizes
    double prob_connexion = 0.8;  // Probability of edge creation

    for (int n : tailles) {
        cout << "Test pour un graphe de " << n << " sommets...\n";
        auto graph = genererGrapheAleatoire(n, prob_connexion);

        auto start = chrono::steady_clock::now();
        int result = graph.graphColoring();
        auto end = chrono::steady_clock::now();
        chrono::duration<double, milli> exec = end - start;

        printf("Execution time: %.9f milliseconds\n", exec.count());
        cout << "Coloring result: " << result << " colors used.\n";
        cout << "--------------------------------------\n";
    }
}

int main() {
    testerPlusieursGraphes();
    return 0;
}
