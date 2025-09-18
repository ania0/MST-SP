// Utils.cpp

#include "Utils.h"
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <algorithm>
#include <random>

// Generowanie losowego grafu

// Parametry:
//  - V       : liczba wierzchołków w grafie
//  - density : docelowa gęstość (w procentach) całkowitej liczby możliwych krawędzi
//  - rng     : generator liczb pseudolosowych (std::mt19937)
//  - outCount: tutaj zwracamy faktyczną liczbę wygenerowanych krawędzi
Edge* generateRandomGraph(int V, int density, std::mt19937 &rng, int &outCount) {
    // Maksymalna liczba krawędzi w grafie nieskierowanym: V*(V-1)/2
    int maxE = V * (V - 1) / 2;
    // Liczba krawędzi do wygenerowania: density% z maxE,
    // +50 aby zaokrąglić w dół poprawnie
    int target = (density * maxE + 50) / 100;

    // Tablica flaga do odfiltrowania duplikatów
    bool *used = new bool[V * V];
    std::memset(used, false, sizeof(bool) * V * V);

    // Bufor na wynikowe krawędzie
    Edge *edges = new Edge[target];
    // Rozkłady losowe: waga w [1,100], wierzchołek w [0,V-1]
    std::uniform_int_distribution<int> wd(1, 100), vd(0, V - 1);

    //Drzewo spinające, aby zapewnić spójność
    int cnt = 0;
    for (int i = 1; i < V; ++i) {
        int v = vd(rng) % i;
        int w = wd(rng);
        edges[cnt++] = { i, v, w };
        used[i * V + v] = used[v * V + i] = true;
    }

    // Pozostałe krawędzie do osiągnięcia docelowej gęstości
    while (cnt < target) {
        int u = vd(rng);
        int v = vd(rng);
        if (u == v || used[u * V + v]) continue;
        int w = wd(rng);
        edges[cnt++] = { u, v, w };
        used[u * V + v] = used[v * V + u] = true;
    }

    delete[] used;
    outCount = cnt;
    return edges;
}

// Wczytywanie instancji z pliku tekstowego

// Format pliku:
//  - w pierwszej linii: E V
//  - w kolejnych E liniach: src dest weight
Instance* loadGraphsFromFile(const char *fname, int *outCount) {
    FILE *f = fopen(fname, "r");
    if (!f) {
        *outCount = 0;
        return nullptr;
    }
    int E, V;
    if (fscanf(f, "%d%d", &E, &V) != 2) {
        fclose(f);
        *outCount = 0;
        return nullptr;
    }
    Edge *edges = new Edge[E];
    for (int i = 0; i < E; ++i) {
        fscanf(f, "%d%d%d",
               &edges[i].src,
               &edges[i].dest,
               &edges[i].weight);
    }
    Instance *inst = new Instance[1];
    inst[0].V         = V;
    inst[0].density   = 0;    // nieużywane w trybie testowym
    inst[0].id        = 0;
    inst[0].edges     = edges;
    inst[0].edgeCount = E;
    *outCount = 1;
    fclose(f);
    return inst;
}

// Walidacja minimalnego drzewa rozpinającego

bool validateMST(const Graph &g, Edge *mst, int mstCnt) {
    int n = g.getNumVertices();
    // MST musi mieć dokładnie n-1 krawędzi
    if (mstCnt != n - 1) return false;
    // Union-Find, aby sprawdzić spójność
    UF uf(n);
    for (int i = 0; i < mstCnt; ++i) {
        uf.unite(mst[i].src, mst[i].dest);
    }
    int root = uf.find(0);
    for (int i = 1; i < n; ++i) {
        if (uf.find(i) != root)
            return false;
    }
    return true;
}


// Walidacja najkrótszych ścieżek

// Sprawdza, czy po relaksacji wszystkich krawędzi nie da się już skrócić
bool validateSP(const Graph &g, long long *dist, int V, int src) {
    // odległość do źródła musi być 0
    if (dist[src] != 0) return false;

    // Pobieramy listę następników
    AdjNode **succ = g.getSuccessors();
    // Sprawdzamy warunek optymalności (brak możliwości dalszej relaksacji)
    for (int u = 0; u < V; ++u) {
        for (AdjNode *p = succ[u]; p; p = p->next) {
            if (dist[u] + p->weight < dist[p->dest]) {
                // sprzątanie
                for (int i = 0; i < V; ++i) {
                    AdjNode *q = succ[i];
                    while (q) { AdjNode *t = q->next; delete q; q = t; }
                }
                delete[] succ;
                return false;
            }
        }
    }

    // sprzątanie
    for (int i = 0; i < V; ++i) {
        AdjNode *q = succ[i];
        while (q) { AdjNode *t = q->next; delete q; q = t; }
    }
    delete[] succ;
    return true;
}
