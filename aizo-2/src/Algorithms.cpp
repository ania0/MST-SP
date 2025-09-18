#include "Algorithms.h"
#include "MatrixGraph.h"
#include "ListGraph.h"
#include "UnionFind.h"
#include "Heap.h"
#include <climits>
#include <algorithm>
#include <time.h>

//  TIMER – pomocnicza funkcja zwracająca czas w ms od uruchomienia programu
//  Używa zegara MONOTONIC, więc nie „cofa się”, jeśli systemowa data zostanie
//  zmieniona w trakcie pomiaru.

static ms_t now_ms()
{
    struct timespec t;                     // struktura <time.h> (sekundy + nanosekundy)
    clock_gettime(CLOCK_MONOTONIC, &t);    // odczyt zegara
    return t.tv_sec * 1e3 + t.tv_nsec / 1e6; // konwersja: s-->ms + ns-->ms
}


//  buildEdgesFromIncidence()
 /*
  Zamienia kolumnową macierz incydencji (V×E) na tablicę Edge[E].
    inc[v][e] != 0  -->waga krawędzi między DWOMA wierszami danej kolumny.
  Założenie: graf jest nieskierowany – każda kolumna posiada dokładnie dwa
             nie-zerowe wpisy (symetryczne wagi).
  Uwagi:     pamięć na Edge[] przydzielana dynamicznie, caller musi delete[].
*/
static Edge *buildEdgesFromIncidence(const int *const *inc, int V, int E)
{
    Edge *edges = new Edge[E];             // bufor wynikowy
    for (int e = 0; e < E; ++e)            // iteracja po kolumnach
    {
        int src  = -1, dest = -1, w = 0;   // szukamy dwóch wierszy !=0
        for (int v = 0; v < V; ++v)
        {
            int wt = inc[v][e];
            if (wt)                        // znaleźliśmy koniec krawędzi
            {
                if (src == -1) {           // pierwszy trafiony wiersz
                    src = v; w = wt;
                } else {                   // drugi wiersz -> domykamy krawędź
                    dest = v;
                    break;                 // kolumna kompletna
                }
            }
        }
        edges[e] = {src, dest, w};         // zapis do tabeli Edge
    }
    return edges;
}

/*
  KruskalMST – algorytm Kruskala (MST)

   Pobiera wszystkie krawędzie (z macierzy lub listy) i wrzuca je do kopca
    uporządkowanego wg wagi.
  Następnie wybiera krawędzie rosnąco, łącząc komponenty Union-Finda,
    dopóki nie uzyska V-1 krawędzi.
*/
DynamicArray<Edge> KruskalMST(const Graph &g, ms_t &outTime)
{
    ms_t t0 = now_ms();                    // start pomiaru

    int   eCnt;                            // liczba krawędzi
    Edge *edges = nullptr;                 // bufor Edge[eCnt]

    if (auto mg = dynamic_cast<const MatrixGraph*>(&g))
    {
        // wariant MACIERZOWY
        int V = mg->getNumVertices();
        int E = mg->getEdgeCount();
        edges = buildEdgesFromIncidence(mg->getIncidenceMatrix(), V, E);
        eCnt  = E;
    }
    else
    {
        //lista
        edges = g.getEdgeList(eCnt);
    }

    MinHeap heap;                          // kopiec min-heap na krawędziach
    for (int i = 0; i < eCnt; ++i)         // wrzucamy wszystkie krawędzie
        heap.push(edges[i]);

    UF uf(g.getNumVertices());             // Union-Find (DSU)
    DynamicArray<Edge> mst;                // wynikowe drzewo

    // wybieramy najlżejsze krawędzie, które łączą różne składowe
    while (!heap.empty() && mst.size() < g.getNumVertices()-1)
    {
        Edge e = heap.pop();               // najtańsza dostępna krawędź
        if (uf.unite(e.src, e.dest))       // jeśli scala dwa różne zbiory
            mst.push(e);                   // dodaj ją do MST
    }

    delete[] edges;                        // zwolnienie bufora
    outTime = now_ms() - t0;               // całkowity czas algorytmu
    return mst;
}



 /* PrimCore()  rdzeń algorytmu Prima
  Parametry:
    V        – liczba wierzchołków
    incList  – tablica V struktur DynamicArray<int>;
               incList[v] przechowuje indeksy krawędzi incydentnych z v
    edgeArr  – tablica Edge[E] (wszystkie krawędzie z wagami)
  Zwraca:
    DynamicArray<Edge> zawierający krawędzie drzewa MST.
*/
static DynamicArray<Edge> PrimCore(int V,
                                   DynamicArray<int> *incList,
                                   Edge *edgeArr)
{
    bool *used = new bool[V]();         // odwiedzone wierzchołki (0=nie,1=tak)
    MinHeap heap;                       // kopiec krawędzi przekraczających cięcie
    DynamicArray<Edge> mst;             // wynik

    //Startujemy od wierzchołka 0 */
    used[0] = true;
    for (int k = 0; k < incList[0].size(); ++k)      // wszystkie krawędzie z 0
    {
        int idx = incList[0][k];
        const Edge &ed = edgeArr[idx];
        int other      = (ed.src == 0 ? ed.dest : ed.src);
        heap.push({0, other, ed.weight});
    }

    // Główna pętla Prima
    while (!heap.empty() && mst.size() < V - 1)
    {
        Edge e = heap.pop();            // najtańsza krawędź z kopca
        if (used[e.dest])               // jeśli kończy się w już odwiedzonym,
            continue;                   // ignorujemy
        used[e.dest] = true;            // włączamy nowy wierzchołek do MST
        mst.push(e);

        // dodaj do kopca wszystkie krawędzie wychodzące z e.dest
        for (int k = 0; k < incList[e.dest].size(); ++k)
        {
            int idx        = incList[e.dest][k];
            const Edge &ed = edgeArr[idx];
            int other      = (ed.src == e.dest ? ed.dest : ed.src);
            if (!used[other])
                heap.push({e.dest, other, ed.weight});
        }
    }

    delete[] used;                      // sprzątanie
    return mst;
}

//  PRIM – rozdzielanie na macierz albo listę
//  PrimMST  –  implementacja algorytmu Prima (drzewo spinające) dla dwóch
//               typów reprezentacji grafu.

//  g        – obiekt klasy dziedziczącej po Graph (MatrixGraph | ListGraph)
//   outTime  – zmierzony czas w milisekundach (wartość zwracana przez referencję)
//   zwrot    – DynamicArray<Edge> zawierający krawędzie drzewa MST
DynamicArray<Edge> PrimMST(const Graph &g, ms_t &outTime)
{
    ms_t t0 = now_ms();            // start timera

    // Macierz
    if (auto mg = dynamic_cast<const MatrixGraph *>(&g))
    {
        int n = mg->getNumVertices();          // liczba wierzchołków
        int E = mg->getEdgeCount();            // liczba kolumn (krawędzi)
        const int *const *inc = mg->getIncidenceMatrix();

        // Zamiana macierzy incydencji → tablica Edge[E]
        Edge *edgeArr = buildEdgesFromIncidence(inc, n, E);

        // incList[v] = dynamiczna lista indeksów krawędzi incydentnych z v
        auto incList = new DynamicArray<int>[n];
        for (int i = 0; i < E; ++i) {
            incList[edgeArr[i].src ].push(i);
            incList[edgeArr[i].dest].push(i);
        }

        //  Wywołujemy wspólny rdzeń algorytmu (kopiec + visited[])
        auto mst = PrimCore(n, incList, edgeArr);

        // sprzątanie przydzielonych struktur pomocniczych
        delete[] incList;
        delete[] edgeArr;

        outTime = now_ms() - t0;   //  zatrzymanie timera
        return mst;                // zwracamy gotowe drzewo MST
    }

    //Lista
    int n = g.getNumVertices();
    AdjNode **succ = g.getSuccessors(); // kopia listy następników (każdy AdjNode heap-allocated)

    bool *used = new bool[n]();    // tablica odwiedzonych (inicjalizacja zerami)
    MinHeap heap;                  // min-heap przechowujący krawędzie przekraczające cięcie
    DynamicArray<Edge> mst;        // wynik – krawędzie drzewa

    // inicjalizacja od wierzchołka 0
    used[0] = true;
    for (AdjNode *p = succ[0]; p; p = p->next)
        heap.push({0, p->dest, p->weight});

    // główna pętla Prima
    while (!heap.empty() && mst.size() < n - 1)
    {
        Edge e = heap.pop();           // najlżejsza krawędź na brzegu
        if (used[e.dest])              // jeśli prowadzi do już odwiedzonego poddrzewa → pomiń
            continue;
        used[e.dest] = true;           // włącz wierzchołek do drzewa
        mst.push(e);                   // zapisz krawędź w wyniku

        // dodaj wszystkie krawędzie wychodzące z nowego wierzchołka
        for (AdjNode *p = succ[e.dest]; p; p = p->next)
            if (!used[p->dest])
                heap.push({e.dest, p->dest, p->weight});
    }

    //  zwolnienie skopiowanych list następców
    for (int i = 0; i < n; ++i)
    {
        AdjNode *p = succ[i];
        while (p)
        {
            AdjNode *t = p->next;
            delete p;                  // każdy węzeł został zaalokowany przez getSuccessors()
            p = t;
        }
    }
    delete[] succ;
    delete[] used;

    outTime = now_ms() - t0;           // zatrzymanie timera
    return mst;                        // zwracamy drzewo MST
}

//  DIJKSTRA – wyszukiwanie najkrótszej ścieżki

//   Funkcja działa dla dwóch reprezentacji grafu:
//    MatrixGraph – macierz incydencji (kolumny = krawędzie)
//         – najpierw z macierzy budujemy tablicę Edge[E],
//           a potem dla każdego wierzchołka listę incydentnych indeksów.
//
//      ListGraph  – lista następników
//         – krawędzie pobieramy bezpośrednio z list (AdjNode*),
//
//  Kopiec binarny implementowany „ręcznie” (tablica dynamiczna + przywracanie wlasnosci kopca).

//  Parametry we/wy
//     g        – graf wejściowy (const)
//     src      – numer wierzchołka źródłowego
//     pred     – (out) DynamicArray<int>  z poprzednikami
//     outTime  – (out) czas wykonywania algorytmu w ms
//     Zwraca   – DynamicArray<long long>  z odległościami od src

DynamicArray<long long> DijkstraSP(const Graph &g, int src, DynamicArray<int> &pred, ms_t &outTime) {
    ms_t t0 = now_ms(); //  start timera

    // WARIANT MACIERZOWY
    if (auto mg = dynamic_cast<const MatrixGraph *>(&g))
    {
        int n = mg->getNumVertices();      // liczba wierzchołków
        int E = mg->getEdgeCount();        // liczba kolumn (krawędzi)
        const int *const *inc = mg->getIncidenceMatrix();

        //  Zamiana macierzy incydencji na tablicę Edge[E]
        Edge *edgeArr = buildEdgesFromIncidence(inc, n, E);

        //  incList[v] = lista indeksów krawędzi incydentnych z v
        auto incList = new DynamicArray<int>[n];
        for (int i = 0; i < E; ++i)
        {
            incList[edgeArr[i].src ].push(i);
            incList[edgeArr[i].dest].push(i);
        }

        // Inicjalizacja tablic odległości i poprzedników
        const long long INF = LLONG_MAX / 4;
        auto dist = new long long[n];
        pred      = DynamicArray<int>();
        for (int i = 0; i < n; ++i) {
            dist[i] = INF;
            pred.push(-1);
        }
        dist[src] = 0;                     // źródło ma odległość 0

        //  Własny kopiec binarny: Item = (d,u)
        struct Item { long long d; int u; };

        Item *H   = nullptr;               // tablica kopca
        int   Hsz = 0;                     // liczba elementów
        int   Hcap = 0;                    // pojemność tablicy

        //  funkcja wstawiania do kopca
        auto pushH = [&](Item x)
        {
            if (Hsz == Hcap)               // powiększ tablicę jeżeli brak miejsca
            {
                Hcap = Hcap ? Hcap * 2 : 1;
                Item *T = new Item[Hcap];
                for (int i = 0; i < Hsz; ++i) T[i] = H[i];
                delete[] H;
                H = T;
            }
            int i = Hsz++;                 // wstaw na koniec
            H[i] = x;
            // bubble-up – przywrócenie własności kopca (min-heap)
            while (i > 0)
            {
                int p = (i - 1) / 2;
                if (H[p].d <= H[i].d) break;
                std::swap(H[p], H[i]);
                i = p;
            }
        };
        // funkcja wyjmowania minimum
        auto popH = [&]() -> Item
        {
            Item r  = H[0];                // korzeń (minimum)
            H[0]    = H[--Hsz];            // przesuwamy ostatni na początek
            int i   = 0;
            // sift-down
            while (true)
            {
                int l = 2 * i + 1, r2 = 2 * i + 2, m = i;
                if (l  < Hsz && H[l ].d < H[m].d) m = l;
                if (r2 < Hsz && H[r2].d < H[m].d) m = r2;
                if (m == i) break;
                std::swap(H[i], H[m]);
                i = m;
            }
            return r;
        };

        // Dijkstra: pętla główna
        pushH({0, src});
        while (Hsz)
        {
            Item it = popH();              // wierzchołek o minimalnej d
            if (it.d > dist[it.u])         //czy znaleziono juz krotszą drogę, jesli tak, to mozemy pominąć, poniewaz znamy krotsza droge do u
                continue;
            // relaksacja wszystkich krawędzi wychodzących z u (po incList)
            for (int k = 0; k < incList[it.u].size(); ++k)
            {
                int idx        = incList[it.u][k];
                const Edge &ed = edgeArr[idx];
                int v          = (ed.src == it.u ? ed.dest : ed.src);
                long long nd   = it.d + ed.weight;
                if (nd < dist[v])           // czy sciezka jest lepsza niz poprzednia
                {
                    dist[v] = nd;
                    pred[v] = it.u;
                    pushH({nd, v});
                }
            }
        }

        //  konwersja wyniku do DynamicArray<long long>
        DynamicArray<long long> out;
        for (int i = 0; i < n; ++i) out.push(dist[i]);

        //  sprzątanie pamięci pomocniczej
        delete[] H;
        delete[] incList;
        delete[] edgeArr;
        delete[] dist;

        outTime = now_ms() - t0;           // czas wykonania
        return out;
    }

    // WARIANT LISTOWY
    int n = g.getNumVertices();
    AdjNode **succ = g.getSuccessors();    // kopia list (bo funkcja zwraca kopię)

    //  inicjalizacja
    const long long INF = LLONG_MAX / 4;
    auto dist = new long long[n];
    pred      = DynamicArray<int>();
    for (int i = 0; i < n; ++i) {
        dist[i] = INF;
        pred.push(-1);
    }
    dist[src] = 0;

    // własny kopiec binarny
    struct Item { long long d; int u; };

    Item *H2   = nullptr;   int H2sz = 0, H2cap = 0;

    auto pushH2 = [&](Item x)
    {
        if (H2sz == H2cap) {
            H2cap = H2cap ? H2cap * 2 : 1;
            Item *T = new Item[H2cap];
            for (int j = 0; j < H2sz; ++j) T[j] = H2[j];
            delete[] H2; H2 = T;
        }
        int idx = H2sz++;   H2[idx] = x;
        while (idx) {
            int p = (idx - 1) / 2;
            if (H2[p].d <= H2[idx].d) break;
            std::swap(H2[p], H2[idx]);
            idx = p;
        }
    };
    auto popH2 = [&]() -> Item
    {
        Item r  = H2[0];
        H2[0]   = H2[--H2sz];
        int idx = 0;
        while (true) {
            int l = 2 * idx + 1, r2 = 2 * idx + 2, m = idx;
            if (l  < H2sz && H2[l ].d < H2[m].d) m = l;
            if (r2 < H2sz && H2[r2].d < H2[m].d) m = r2;
            if (m == idx) break;
            std::swap(H2[idx], H2[m]);
            idx = m;
        }
        return r;
    };

    pushH2({0, src});
    while (H2sz)
    {
        Item cur = popH2();
        if (cur.d > dist[cur.u])           // wpis przeterminowany
            continue;
        for (AdjNode *p = succ[cur.u]; p; p = p->next)
        {
            int v        = p->dest;
            long long nd = cur.d + p->weight;
            if (nd < dist[v])
            {
                dist[v]  = nd;
                pred[v]  = cur.u;
                pushH2({nd, v});
            }
        }
    }

    //  DynamicArray<long long> wynik
    DynamicArray<long long> out;
    for (int i = 0; i < n; ++i) out.push(dist[i]);

    // sprzątanie kopii list sąsiedztwa
    delete[] H2;
    for (int i = 0; i < n; ++i)
    {
        AdjNode *p = succ[i];
        while (p) {
            AdjNode *t = p->next;
            delete p;                       // usuń przydzielone węzły
            p = t;
        }
    }
    delete[] succ;
    delete[] dist;

    outTime = now_ms() - t0;                // czas całkowity
    return out;
}
//  BellmanFordSP –algorytm Bellmana-Forda z detekcją cyklu ujemnego.

//   g        – dowolna klasa pochodna Graph (macierzowa lub listowa)
//  src      – wierzchołek źródłowy
//  dist     – (out) tablica najkrótszych odległości
//  pred     – (out) poprzednicy na najkrótszych ścieżkach
//   outTime  – (out) zmierzony czas wykonania w milisekundach
bool BellmanFordSP(const Graph &g, int src,
                   DynamicArray<long long> &dist,
                   DynamicArray<int> &pred,
                   ms_t &outTime)
{
    ms_t t0 = now_ms();                 // start timera

    int n = g.getNumVertices();         // liczba wierzchołków
    const long long INF = LLONG_MAX/4;  // „nieskończoność” (bez ryzyka przepełnienia)

    int   eCnt;                         // liczba krawędzi
    Edge *edges = nullptr;              // bufor na krawędzie do relaksacji

    // wybór reprezentacji
    if (auto mg = dynamic_cast<const MatrixGraph*>(&g))
    {
        //  wariant MACIERZOWY
        int E                 = mg->getEdgeCount();      // kolumny macierzy
        const int* const* inc = mg->getIncidenceMatrix();// wskaźnik do macierzy
        edges = buildEdgesFromIncidence(inc, n, E);      //konwersja kolumn → Edge[]
        eCnt  = E;
    }
    else
    {
        //  wariant LISTOWY – gotowa tablica krawędzi od grafu
        edges = g.getEdgeList(eCnt);
    }

    // inicjalizacja odległości
    dist = DynamicArray<long long>();                    // alokujemy dynamiczny wektor
    pred = DynamicArray<int>();
    for (int i = 0; i < n; ++i)                          // domyślnie nieskonczonosc i brak poprzednika
    {
        dist.push(INF);
        pred.push(-1);
    }
    dist[src] = 0;                                       // odległość do źródła = 0

    // główna pętla relaksacji
    //  Wykonujemy (n-1) przebiegów po wszystkich krawędziach
    for (int k = 1; k < n; ++k)
    {
        for (int i = 0; i < eCnt; ++i)
        {
            auto &e  = edges[i];                         // krawędź (src,dest,weight)
            long long nd = dist[e.src] + e.weight;       // hipotetyczna nowa odległość
            if (nd < dist[e.dest])                       // jeśli krótsza
            {
                dist[e.dest] = nd;                       // aktualizuj koszt
                pred[e.dest] = e.src;                    // i poprzednika
            }
        }
    }

    //sprawdzanie cyklu ujemnego
    bool ok = true;
    for (int i = 0; i < eCnt; ++i)
    {
        auto &e = edges[i];
        if (dist[e.src] + e.weight < dist[e.dest])       // wciąż można poprawić, cykl < 0
        {
            ok = false;
            break;
        }
    }
    // ok == true  → znaleziono poprawne najkrótsze ścieżki
     //   ok == false → istnieje cykl ujemny osiągalny z src

    //  sprzątanie i raport czasu
    delete[] edges;                                      // bufor Edge[E] dynamicznie alokowany
    outTime = now_ms() - t0;                             // całkowity czas trwania (ms)
    return ok;                                           // true = brak cyklu ujemnego
}

