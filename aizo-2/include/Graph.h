#ifndef GRAPH_H
#define GRAPH_H

#include "Edge.h"

// Węzeł listy sąsiedztwa
struct AdjNode {
    int dest;       // docelowy wierzchołek
    int weight;     // waga krawędzi
    AdjNode *next;  // następny element listy
};

// Abstrakcyjny interfejs grafu
class Graph {
protected:
    int V;  // liczba wierzchołków
    Graph(int v): V(v) {}      // **must** have this ctor so derived can call Graph(v)
public:
    virtual ~Graph() {}

    // Dodaje skierowaną krawędź u→v o wadze w
    virtual void addEdge(int u, int v, int w) = 0;

    // Lista następców (wychodzące krawędzie)
    virtual AdjNode** getAdjList() const = 0;
    // Lista poprzedników (wchodzące krawędzie)
    virtual AdjNode** getPredList() const = 0;

    // Legacy convenience for code expecting getSuccessors()/getPredecessors()
    AdjNode** getSuccessors() const { return getAdjList(); }
    AdjNode** getPredecessors() const { return getPredList(); }

    // Macierz incydencji V×E
    virtual const int* const* getIncidenceMatrix() const = 0;
    virtual int getEdgeCount()           const = 0;

    // Tablica wszystkich krawędzi
    virtual Edge* getEdgeList(int &outCount) const = 0;

    int getNumVertices() const { return V; }
};

#endif // GRAPH_H
