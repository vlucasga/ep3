/*
 * EP3 - Introdução à Análise de Algoritmos
 * Algoritmo aproximativo para o Problema do Caixeiro Viajante:
 * 2-aproximação pela árvore geradora mínima (APPROX-TSP-TOUR do CLRS).
 *
 * CÓDIGO COPIADO LITERALMENTE (versão em C++), sem nenhuma alteração, de:
 *   GeeksforGeeks, "Approximate solution for Travelling Salesman Problem
 *   using MST", seção "Using Minimum Spanning Tree - 2 Approximate Algorithm".
 *   https://www.geeksforgeeks.org/approximate-solution-for-travelling-salesman-problem-using-mst/
 *   Página atualizada em 23/07/2025; acessada em 30/11/2026.
 *
 * Só este comentário foi acrescentado. Tudo abaixo dele é idêntico ao site.
 *
 * Compilação: g++ -O2 -std=c++17 -o tsp_aprox tsp_aprox.cpp
 * Uso:        ./tsp_aprox
 *             (a entrada é a matriz cost[][] escrita no main)
 */

#include <bits/stdc++.h>
using namespace std;

// function to calculate the cost of the tour
int tourCost(vector<vector<int>> &tour) {
    int cost = 0;
    for(auto edge: tour) {
        cost += edge[2];
    }
    return cost;
}

// function to find the eulerian circuit
void eulerianCircuit(vector<vector<vector<int>>> &adj, int u, 
        vector<int> &tour, vector<bool> &visited, int parent) {
    visited[u] = true;
    tour.push_back(u);

    for(auto neighbor: adj[u]) {
        int v = neighbor[0];
        if(v == parent) continue;

        if(!visited[v]) {
            eulerianCircuit(adj, v, tour, visited, u);
        }
    }
}

// function to find the minimum spanning tree
vector<vector<int>> findMST(
    vector<vector<vector<int>>> &adj, int &mstCost) {
    int n = adj.size();

    // to marks the visited nodes
    vector<bool> visited(n, false);

    // stores edges of minimum spanning tree
    vector<vector<int>> mstEdges ;

    priority_queue<vector<int>, 
        vector<vector<int>>, greater<vector<int>>> pq;

    pq.push({0, 0, -1});

    while(!pq.empty()) {
        vector<int> current = pq.top();
        pq.pop();

        int u = current[1];
        int weight = current[0];
        int parent = current[2];

        if(visited[u]) continue;

        mstCost += weight;
        visited[u] = true;

        if(parent != -1) {
            mstEdges.push_back({u, parent, weight});
        }

        for(auto neighbor: adj[u]) {
            int v = neighbor[0];
            if(v == parent) continue;
            int w = neighbor[1];

            if(!visited[v]) {
                pq.push({w, v, u});
            }
        }
    }
    return mstEdges;
}

// function to implement approximate TSP
vector<vector<int>> approximateTSP(
        vector<vector<vector<int>>> &adj) {
    int n = adj.size();

    // to store the cost of minimum spanning tree
    int mstCost = 0;

    // stores edges of minimum spanning tree
    vector<vector<int>> mstEdges = findMST(adj, mstCost);

    // to mark the visited nodes
    vector<bool> visited(n, false);

    // create adjacency list for mst
    vector<vector<vector<int>>> mstAdj(n);
    for(auto e: mstEdges) {
        mstAdj[e[0]].push_back({e[1], e[2]});
        mstAdj[e[1]].push_back({e[0], e[2]});
    }

    // to store the eulerian tour
    vector<int> tour;
    eulerianCircuit(mstAdj, 0, tour, visited, -1);

    // add the starting node to the tour
    tour.push_back(0);

    // to store the final tour path
    vector<vector<int>> tourPath;

    for(int i = 0; i < tour.size() - 1; i++) {
        int u = tour[i];
        int v = tour[i + 1];
        int weight = 0;

        // find the weight of the edge u -> v
        for(auto neighbor: adj[u]) {
            if(neighbor[0] == v) {
                weight = neighbor[1];
                break;
            }
        }

        // add the edge to the tour path
        tourPath.push_back({u, v, weight});
    }

    return tourPath;
}

// function to calculate if the 
// triangle inequality is violated
bool triangleInequality(vector<vector<vector<int>>> &adj) {
    int n = adj.size();

    // Sort each adjacency list based 
    // on the weight of the edges
    for(int i = 0; i < n; i++) {
        sort(adj[i].begin(), adj[i].end(), 
            [](const vector<int> &a, const vector<int> &b) {
            return a[1] < b[1];
        });
    }

    // check triangle inequality for each 
    // triplet of nodes (u, v, w)
    for(int u = 0; u < n; u++) {
        for(auto x: adj[u]) {
            int v = x[0];
            int costUV = x[1];

            for(auto y: adj[v]) {
                int w = y[0];
                int costVW = y[1];

                // check if there is an edge u -> w
                // check the triangle inequality
                for(auto z: adj[u]) {
                    if(z[0] == w) {
                        int costUW = z[1];

                        // if the triangle inequality is violated
                        if((costUV + costVW < costUW) && (u < w)) {
                            return true;
                        }
                    }
                }
            }
        }
    }

    // no violations found
    return false;
}

// function to create the adjacency list
vector<vector<vector<int>>> createList(
                    vector<vector<int>> &cost) {
    int n = cost.size();

    // to store the adjacency list
    vector<vector<vector<int>>> adj(n);

    for(int u = 0; u < n; u++) {
        for(int v = 0; v < n; v++) {

            // if there is no edge between u and v
            if(cost[u][v] == 0) continue;

            // add the edge to the adjacency list
            adj[u].push_back({v, cost[u][v]});
        }
    }

    return adj;
}

// function to solve the travelling salesman problem
int tsp(vector<vector<int>> &cost) {

    // create the adjacency list
    vector<vector<vector<int>>> adj = createList(cost);

    /* check for triangle inequality violations
    if(triangleInequality(adj)) {
        cout << "Triangle Inequality Violation" << endl;
        return -1;
    } */

    // construct the travelling salesman tour
    vector<vector<int>> tspTour = approximateTSP(adj);

    // calculate the cost of the tour
    int tspCost = tourCost(tspTour);

    return tspCost;

}

int main(){
    vector<vector<int>> cost = {
        {0, 1000, 5000},
        {5000, 0, 1000},
        {1000, 5000, 0}
    };

    cout << tsp(cost);
    return 0;
}
