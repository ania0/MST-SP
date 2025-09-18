#ifndef UTILS_H
#define UTILS_H

#include "Instance.h"
#include <random>
#include "Graph.h"
#include "Edge.h"
#include "UnionFind.h"


// Generuje graf losowy: najpierw drzewo rozpinające, potem uzupełnia krawędzie do zadanej gęstości
Edge* generateRandomGraph(int V,int density,std::mt19937 &rng,int &outCount);
// Wczytuje pojedynczą instancję z pliku: najpierw E i V, potem kolejne krawędzie
Instance* loadGraphsFromFile(const char *fname,int *outCount);

// Walidacja wyników
bool validateMST(const Graph &g, Edge *mst,int mstCnt);
bool validateSP(const Graph &g, long long *dist,int V,int src);

#endif // UTILS_H