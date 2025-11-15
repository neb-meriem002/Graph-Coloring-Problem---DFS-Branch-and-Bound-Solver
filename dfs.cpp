#include <iostream>
#include <vector>
#include <bits/stdc++.h>
#include <cstdlib> 
#include <ctime>   
#include <chrono>  
using namespace std;
using namespace std::chrono;

bool dfs(int v, const vector<vector<int>>& graph, vector<int>& colors, int max_colors) {
    // Essayer toutes les couleurs possibles
    for (int color = 0; color < max_colors; ++color) {
        bool valid = true;

        // Verifier si la couleur est valide pour tous les voisins
        for (int neighbor : graph[v]) {
            if (colors[neighbor] == color) {
                valid = false;
                break;
            }
        }

        if (valid) {
            // Assigner la couleur
            colors[v] = color;

            // Passer au sommet suivant
            if (v + 1 < graph.size()) {
                if (dfs(v + 1, graph, colors, max_colors)) {
                    return true;
                }
            } else {
                return true; 
            }

             
            colors[v] = -1;
        }
    }

    return false; // echec si aucune couleur ne fonctionne
}

vector<int> colorierGraphe(const vector<vector<int>>& graph) {
    int n = graph.size();
    vector<int> colors(n, -1); // Initialiser les couleurs à -1

    if (dfs(0, graph, colors,n)) {
        return colors; // Retourner la coloration du graphe
    } else {
        return {}; // Aucun coloriage valide trouve
    }

    return {}; // Aucun coloriage valide trouve
}

bool isValidColoring(const vector<vector<int>>& graph, const vector<int>& colors) {
    for (int v = 0; v < graph.size(); ++v) {
        for (int neighbor : graph[v]) {
            if (colors[v] == colors[neighbor]) {
                return false;
            }
        }
    }
    return true;
}

vector<vector<int>> genererGrapheAleatoire(int n, double p) {
    vector<vector<int>> graph(n);
    srand(time(0)); // Seed random number generator

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (rand() / double(RAND_MAX) < p) {
                graph[i].push_back(j);
                graph[j].push_back(i);
            }
        }
    }

    return graph;
}
size_t calculerMemoireGraph(const vector<vector<int>>& graph) {
    size_t totalSize = 0;

    // Memory used by the main vector
    totalSize += sizeof(graph); 

     
    for (const auto& adjList : graph) {
        totalSize += sizeof(adjList);                 
        totalSize += adjList.capacity() * sizeof(int);  
    }

    return totalSize;
}


void testerPlusieursGraphes() {
    vector<int> tailles = {500, 1000, 2000, 5000, 10000, 12000, 15000, 18000}; 
    double prob_connexion = 0.5;  // Probability of edge creation between vertices

    for (int n : tailles) {
        cout << "Test pour un graphe de " << n << " sommets...\n";

        
        auto graph = genererGrapheAleatoire(n, prob_connexion);


        size_t memoireOccupee = calculerMemoireGraph(graph);
        cout << "Memoire utilisee par le graphe : " << memoireOccupee / 1024.0 << " Ko\n";

        
        cout << "Coloring process is starting \n";
          
        auto start = chrono::steady_clock::now();
        vector<int> result = colorierGraphe(graph);
        auto end = chrono::steady_clock::now();

        cout <<"Le nombre des coulers : "<< *max_element(result.begin(), result.end())+1<< "\n";

        chrono::duration<double, milli> exec = end - start;
        printf("Execution time: %.9f milliseconds\n", exec.count());

        if (!result.empty()) {
            cout << "Coloriage trouve.\n";
            // for (int i = 0; i < result.size(); ++i) {
            //     cout << "Sommet " << i << " -> Couleur " << result[i] << "\n";
            // }
        } else {
            cout << "Aucun coloriage valide trouve\n";
        }
        cout << "--------------------------------------\n";
    }
}

int main() {


    vector<vector<int>> graph = {
        {1, 2, 3, 4, 5},   // Sommets voisins de 0
        {0, 2, 3, 4, 5},      // Sommets voisins de 1
        {0, 1, 3, 4, 5},   // Sommets voisins de 2
        {0, 1, 2, 4, 5},      // Sommets voisins de 3
        {0, 1, 2, 3, 5},         // Sommets voisins de 4
        {0, 1, 2, 3, 4}          // Sommets voisins de 5
    };
    
    size_t memoireOccupee = calculerMemoireGraph(graph);
    cout << "Memoire utilisee par le graphe : " << memoireOccupee / 1024.0 << " Ko\n";

    auto start = chrono::steady_clock::now();
    vector<int> result = colorierGraphe(graph);
    auto end = chrono::steady_clock::now();

    cout <<"Le nombre des coulers : "<< *max_element(result.begin(), result.end())+1<< "\n";

    chrono::duration<double, milli> exec = end - start;
    printf("Execution time: %.9f milliseconds\n", exec.count());

    if (result.empty()) {
        cout << "Aucun coloriage valide trouve\n";
    } else {
        cout << "Coloriage du graphe \"exemple graphe complet de 6 sommets \" :\n";
        for (int i = 0; i < result.size(); i++) {
            cout << "Sommet " << i << " -> Couleur " << result[i] << "\n";
        }
    }
    cout << "--------------------------------------\n";
    graph = {
        {},   // Sommets voisins de 0
        {},      // Sommets voisins de 1
        {},   // Sommets voisins de 2
        {},      // Sommets voisins de 3
        {},         // Sommets voisins de 4
        {}          // Sommets voisins de 5
    };

    memoireOccupee = calculerMemoireGraph(graph);
    cout << "Memoire utilisee par le graphe : " << memoireOccupee / 1024.0 << " Ko\n";
    
    
    start = chrono::steady_clock::now();
    result = colorierGraphe(graph);
    end = chrono::steady_clock::now();

    cout <<"Le nombre des coulers : "<< *max_element(result.begin(), result.end())+1<< "\n";

    exec = end - start;
    printf("Execution time: %.9f milliseconds\n", exec.count());

    if (result.empty()) {
        cout << "Aucun coloriage valide trouve\n";
    } else {
        cout << "Coloriage du graphe \"exemple graphe independant 6 sommets\" :\n";
        for (int i = 0; i < result.size(); i++) {
            cout << "Sommet " << i << " -> Couleur " << result[i] << "\n";
        }
    }
    cout << "--------------------------------------\n";
    graph = {
        {1, 2, 3},   // Sommets voisins de 0
        {0, 4, 5},      // Sommets voisins de 1
        {0, 3, 4, 5},   // Sommets voisins de 2
        {0, 2, 4},      // Sommets voisins de 3
        {1, 2, 3},         // Sommets voisins de 4
        {1, 2}          // Sommets voisins de 5
    };

    memoireOccupee = calculerMemoireGraph(graph);
    cout << "Memoire utilisee par le graphe : " << memoireOccupee / 1024.0 << " Ko\n";
    
    
    start = chrono::steady_clock::now();
    result = colorierGraphe(graph);
    end = chrono::steady_clock::now();

    cout <<"Le nombre des coulers : "<< *max_element(result.begin(), result.end())+1<< "\n";

    exec = end - start;
    printf("Execution time: %.9f milliseconds\n", exec.count());

    if (result.empty()) {
        cout << "Aucun coloriage valide trouve\n";
    } else {
        cout << "Coloriage du graphe \"exemple graphe de 6 sommets  \" :\n";
        for (int i = 0; i < result.size(); i++) {
            cout << "Sommet " << i << " -> Couleur " << result[i] << "\n";
        }
    }


    cout << "--------------------------------------\n";
    testerPlusieursGraphes();
    return 0;
}
