#ifndef INSTANCE_H
#define INSTANCE_H

#include "Edge.h"

// Pojedyncza instancja grafu (losowanego lub z pliku)
typedef struct {
    int V;               // liczba wierzchołków
    int density;         // gęstość (procentowo)
    int id;              // numer instancji (dla powtórzeń)
    Edge *edges;         // tablica krawędzi
    int edgeCount;       // liczba krawędzi
} Instance;

#endif // INSTANCE_H