/*
 * EP3 - Introdução à Análise de Algoritmos
 * Algoritmo exato de tentativa e erro (força bruta) para o Problema do
 * Caixeiro Viajante, usado na comparação da questão 5.
 *
 * CÓDIGO COPIADO LITERALMENTE (versão em C++), sem nenhuma alteração, de:
 *   GeeksforGeeks, "Traveling Salesman Problem (TSP) Implementation".
 *   https://www.geeksforgeeks.org/dsa/traveling-salesman-problem-tsp-implementation/
 *   Página atualizada em 26/11/2024; acessada em 30/11/2026.
 *
 * Só este comentário foi acrescentado. Tudo abaixo dele é idêntico ao site.
 *
 * Compilação: g++ -O2 -std=c++17 -o tsp_forca_bruta tsp_forca_bruta.cpp
 * Uso:        ./tsp_forca_bruta
 *             (a entrada é a matriz cost[][] escrita no main)
 */

// C++ program to find the shortest possible route
// that visits every city exactly once and returns to
// the starting point

#include <bits/stdc++.h>
using namespace std;

int tsp(vector<vector<int>> &cost) {

    // Number of nodes
    int numNodes = cost.size();
    vector<int> nodes;

    // Initialize the nodes excluding the fixed 
   // starting point (node 0)
    for (int i = 1; i < numNodes; i++)
        nodes.push_back(i);

    int minCost = INT_MAX;

    // Generate all permutations of the remaining nodes
    do {
        int currCost = 0;

        // Start from node 0
        int currNode = 0;

        // Calculate the cost of the current permutation
        for (int i = 0; i < nodes.size(); i++) {
            currCost += cost[currNode][nodes[i]];
            currNode = nodes[i];
        }

        // Add the cost to return to the starting node
        currCost += cost[currNode][0];

        // Update the minimum cost if the current cost 
      // is lower
        minCost = min(minCost, currCost);

    } while (next_permutation(nodes.begin(), nodes.end()));

    return minCost;
}

int main() {

    vector<vector<int>> cost = {{0, 10, 15, 20}, 
                                {10, 0, 35, 25}, 
                                {15, 35, 0, 30}, 
                                {20, 25, 30, 0}};

    int res = tsp(cost);
    cout << res << endl;

    return 0;
}
