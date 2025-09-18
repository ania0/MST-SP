#ifndef MATRIXGRAPH_H
#define MATRIXGRAPH_H

#include "Graph.h"
#include "Edge.h"
#include <cstring>      // std::memset


class MatrixGraph : public Graph {
    int  maxE_;     // górne ograniczenie: V*(V-1)
    int  Ecount_;   // liczba aktywnych kolumn (krawędzi)
    int** inc_;     // macierz incydencji V × maxE_

public:
    explicit MatrixGraph(int v)
            : Graph(v),
              maxE_(v * (v - 1)),
              Ecount_(0)
    {
        inc_ = new int*[V];
        for (int i = 0; i < V; ++i) {
            inc_[i] = new int[maxE_];
            std::memset(inc_[i], 0, sizeof(int) * maxE_);
        }
    }

    ~MatrixGraph() override {
        for (int i = 0; i < V; ++i) delete[] inc_[i];
        delete[] inc_;
    }

     // addEdge – zapisuje wagę w tej samej kolumnie

    void addEdge(int u, int v, int w) override {
        if (Ecount_ >= maxE_) return;      // brak wolnych kolumn
        inc_[u][Ecount_] = w;
        inc_[v][Ecount_] = w;
        ++Ecount_;
    }

    /* szybki dostęp do macierzy */
    const int* const* getIncidenceMatrix() const override { return inc_; }
    int               getEdgeCount()        const override { return Ecount_; }

    // getEdgeList –skanuje kolumny i buduje świeżą tablicę Edge[]
    Edge* getEdgeList(int& outCount) const override
    {
        Edge* elist = new Edge[Ecount_];
        for (int e = 0; e < Ecount_; ++e) {
            int src = -1, dest = -1, w = 0;
            for (int v = 0; v < V; ++v) {
                int wt = inc_[v][e];
                if (wt) {
                    if (src == -1) { src = v; w = wt; }
                    else { dest = v; break; }
                }
            }
            elist[e] = {src, dest, w};
        }
        outCount = Ecount_;
        return elist;
    }

    /*--------------------------------------------------------------
      getAdjList – buduje listę następców z macierzy
      Każdy wiersz => lista łuków wychodzących z danego wierzchołka
     --------------------------------------------------------------*/
    AdjNode** getAdjList() const override
    {
        AdjNode** heads = new AdjNode*[V];
        std::memset(heads, 0, sizeof(AdjNode*) * V);

        for (int e = 0; e < Ecount_; ++e) {
            int u = -1, v = -1, w = 0;
            for (int row = 0; row < V; ++row)
                if (inc_[row][e]) {
                    if (u == -1) { u = row; w = inc_[row][e]; }
                    else { v = row; break; }
                }
            /* łuk u→v */
            heads[u] = new AdjNode{v, w, heads[u]};
        }
        return heads;   // CALLER musi zwolnić (usuwać węzły + delete[])
    }

  //    getPredList – analogiczne, ale łuk zapisujemy przy dest

    AdjNode** getPredList() const override
    {
        AdjNode** heads = new AdjNode*[V];
        std::memset(heads, 0, sizeof(AdjNode*) * V);

        for (int e = 0; e < Ecount_; ++e) {
            int u = -1, v = -1, w = 0;
            for (int row = 0; row < V; ++row)
                if (inc_[row][e]) {
                    if (u == -1) { u = row; w = inc_[row][e]; }
                    else { v = row; break; }
                }
            /* łuk v<--u == pred-list */
            heads[v] = new AdjNode{u, w, heads[v]};
        }
        return heads;
    }
};

#endif /* MATRIXGRAPH_H */
