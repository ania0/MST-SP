#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "Graph.h"
#include "Edge.h"
#include "DynamicArray.h"

// symboliczny czas wykonania w milisekundach
using ms_t = double;

DynamicArray<Edge>   PrimMST       (const Graph &g, ms_t &outTime);
DynamicArray<Edge>   KruskalMST    (const Graph &g, ms_t &outTime);
DynamicArray<long long> DijkstraSP (const Graph &g, int src, DynamicArray<int> &pred, ms_t &outTime);
bool                 BellmanFordSP (const Graph &g, int src,
                                    DynamicArray<long long> &dist,
                                    DynamicArray<int> &pred,
                                    ms_t &outTime);

#endif // ALGORITHMS_H
