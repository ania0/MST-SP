#ifndef LISTGRAPH_H
#define LISTGRAPH_H

#include "Graph.h"
#include <cstring>   // std::memset


class ListGraph : public Graph
{
    AdjNode** heads_;

public:
    explicit ListGraph(int v) : Graph(v)
    {
        heads_ = new AdjNode*[V];
        std::memset(heads_, 0, sizeof(AdjNode*) * V);
    }

    ~ListGraph() override
    {
        for (int u = 0; u < V; ++u) {
            AdjNode* p = heads_[u];
            while (p) { AdjNode* nxt = p->next; delete p; p = nxt; }
        }
        delete[] heads_;
    }

  //    addEdge – dodaje łuk u-->v o wadze w (lista jednokierunkowa).
    //  Dla grafu nieskierowanego, add edge jest wywoływane drugi raz
    void addEdge(int u, int v, int w) override
    {
        heads_[u] = new AdjNode{v, w, heads_[u]};
    }

   //   getAdjList – zwraca GŁĘBOKĄ kopię listy sąsiedztwa.
    AdjNode** getAdjList() const override
    {
        AdjNode** out = new AdjNode*[V];
        for (int u = 0; u < V; ++u) {
            AdjNode *src = heads_[u], *dstHead = nullptr, *dstTail = nullptr;
            while (src) {
                AdjNode* c = new AdjNode{src->dest, src->weight, nullptr};
                if (!dstHead) dstHead = c;
                else          dstTail->next = c;
                dstTail = c;
                src = src->next;
            }
            out[u] = dstHead;
        }
        return out;                 // CALLER usuwa węzły + delete[]
    }

     // getPredList – buduje listę poprzedników przez pełne przejście po heads_.
    AdjNode** getPredList() const override
    {
        AdjNode** pred = new AdjNode*[V];
        std::memset(pred, 0, sizeof(AdjNode*) * V);

        for (int u = 0; u < V; ++u)
            for (AdjNode* p = heads_[u]; p; p = p->next)
                pred[p->dest] = new AdjNode{u, p->weight, pred[p->dest]};

        return pred;                // CALLER usuwa
    }

     // getEdgeList – SKANUJE listę sąsiedztwa i wypisuje tablicę Edge[]

    Edge* getEdgeList(int& outCount) const override
    {
        /* policz ile łuków */
        int cnt = 0;
        for (int u = 0; u < V; ++u)
            for (AdjNode* p = heads_[u]; p; p = p->next) ++cnt;

        /* wypisz do tablicy */
        Edge* elist = new Edge[cnt];
        int   idx   = 0;
        for (int u = 0; u < V; ++u)
            for (AdjNode* p = heads_[u]; p; p = p->next)
                elist[idx++] = {u, p->dest, p->weight};

        outCount = cnt;
        return elist;               // CALLER delete[]
    }

    /* Macierz incydencji nie istnieje w wersji listowej */
    const int* const* getIncidenceMatrix() const override { return nullptr; }

    /* Liczba krawędzi nieskierowanych – nieużywane, zwracamy 0 */
    int getEdgeCount() const override { return 0; }
};

#endif /* LISTGRAPH_H */
