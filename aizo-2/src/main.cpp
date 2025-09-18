#include "Config.h"          // Struktura konfiguracji + parser pliku config.txt
#include "MatrixGraph.h"     // Reprezentacja macierzowa (incidence matrix)
#include "ListGraph.h"       // Reprezentacja listowa (lista następników)
#include "Algorithms.h"      // Deklaracje: PrimMST, KruskalMST, DijkstraSP, BellmanFordSP
#include "Utils.h"           // Generator grafów + walidatory

#include <cassert>            // assert()
#include <stdio.h>            // printf/fprintf
#include <stdlib.h>           // malloc/free – tu gł. atoi/ srand itp.
#include <string.h>           // strncmp / mem* / strcpy
#include <time.h>             // clock_gettime
#include <math.h>             // sqrt
#include <random>             // std::mt19937 RNG

// Sortowanie — użyte do wyznaczenia mediany
static void sort_array(double *arr, int n) {
    for (int i = 0; i < n - 1; ++i) {
        int min_idx = i;
        for (int j = i + 1; j < n; ++j)
            if (arr[j] < arr[min_idx])
                min_idx = j;
        if (min_idx != i) {
            double tmp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = tmp;
        }
    }
}

// Timer w milisekundach (double) – używany wszędzie do pomiaru
static double now_ms() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t); // monotonic = odporny na zmiany zegara systemowego
    return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

// Konwersja enum Representation → napis (do plików csv, logów)
static const char* reprToStr(Representation r) {
    return r == MATRIX ? "macierz" : "lista";
}

// Konwersja enum Algorithm → nazwa skrócona
static const char* algToStr(Algorithm a) {
    switch (a) {
        case PRIM:        return "prim";
        case KRUSKAL:     return "kruskal";
        case DIJKSTRA:    return "dijkstra";
        case BELLMANFORD: return "bellmanford";
        default:          return "";
    }
}

int main(int argc, char** argv) {

     // Wczytanie konfiguracji (plik .txt – domyślnie "config.txt")

    const char* configPath = argc > 1 ? argv[1] : "config.txt";
    Config cfg;
    if (!parseConfig(configPath, &cfg)) {
        fprintf(stderr, "Błąd: nie można wczytać pliku '%s'\n", configPath);
        return 1;
    }


     // Inicjalizacja RNG – seed z configu albo z czasu
    unsigned seed = cfg.useSeed ? cfg.seed : (unsigned)time(NULL);
    std::mt19937 rng(seed);

    //TRYB TESTOWY — użytkownik wskazał plik z pojedynczą instancją

    if (cfg.fromFile) {
        int instanceCount = 0;
        Instance* instances = loadGraphsFromFile(cfg.filename, &instanceCount);
        if (!instances || instanceCount == 0) {
            fprintf(stderr, "Błąd: nie udało się wczytać instancji z '%s'\n", cfg.filename);
            return 1;
        }
        Instance &ins = instances[0]; // tylko pierwsza instancja wykorzystywana

        //wybór wierzchołka startowego dla problemu SP
        int src;
        if (cfg.startVertex >= 0 && cfg.startVertex < ins.V) {
            src = cfg.startVertex;
        } else if (cfg.problem == SP) {   // losowy
            src = int(rng() % ins.V);
        } else {
            src = 0;                      // dla MST bez znaczenia
        }
        printf("Początkowy wierzchołek: %d\n", src);


         // TEST: uruchom algorytmy na jednym grafie dla obu reprezentacji

        for (int ri = 0; ri < cfg.repCount; ++ri) {
            Graph* g = cfg.reps[ri] == MATRIX
                       ? static_cast<Graph*>(new MatrixGraph(ins.V))
                       : static_cast<Graph*>(new ListGraph(ins.V));

            // budowa grafu (dodajemy krawędzie)
            for (int i = 0; i < ins.edgeCount; ++i) {
                auto &e = ins.edges[i];
                g->addEdge(e.src, e.dest, e.weight);
                // dla MST potrzebujemy grafu nieskierowanego => krawędź w obie strony
                if (cfg.problem == MST)
                    g->addEdge(e.dest, e.src, e.weight);
            }

            //opcjonalne: wypis reprezentacji grafu
            if (cfg.showGraph) {
                printf("=== GRAF (%s) ===\n", reprToStr(cfg.reps[ri]));
                if (cfg.reps[ri] == MATRIX) {
                    auto* mg = static_cast<MatrixGraph*>(g);
                    int E = mg->getEdgeCount();
                    const int* const* M = mg->getIncidenceMatrix();
                    printf("    ");
                    for (int e = 0; e < E; ++e) printf("%4d", e);
                    printf("\n");
                    for (int v = 0; v < ins.V; ++v) {
                        printf("%4d", v);
                        for (int e = 0; e < E; ++e)
                            printf("%4d", M[v][e]);
                        printf("\n");
                    }
                } else {
                    AdjNode** S = g->getSuccessors();
                    for (int v = 0; v < ins.V; ++v) {
                        printf("%2d:", v);
                        for (AdjNode* p = S[v]; p; p = p->next)
                            printf(" ->%d(%d)", p->dest, p->weight);
                        printf("\n");
                    }
                    // usuniecie kopii list
                    for (int v = 0; v < ins.V; ++v) {
                        AdjNode* p = S[v];
                        while (p) { AdjNode* t = p->next; delete p; p = t; }
                    }
                    delete[] S;
                }
                printf("===================\n");
            }

            // -------------- wykonanie algorytmów ---------------------------
            for (int ai = 0; ai < cfg.algCount; ++ai) {
                Algorithm A = cfg.algorithms[ai];
                printf("--- %s jako %s ---\n", algToStr(A), reprToStr(cfg.reps[ri]));

                if (A == PRIM || A == KRUSKAL) {
                    DynamicArray<Edge> mst; // wynik
                    double dt;              // czas ms
                    if (A == PRIM)
                        mst = PrimMST(*g, dt);
                    else
                        mst = KruskalMST(*g, dt);

                    printf("  czas (ms): %.3f\n", dt);
                    int sumW = 0;
                    for (int k = 0; k < mst.size(); ++k) {
                        auto &e = mst[k];
                        printf("  %d - %d (w=%d)\n", e.src, e.dest, e.weight);
                        sumW += e.weight;
                    }
                    printf("  Suma wag: %d\n", sumW);
                    if (cfg.validate)
                        printf("  Walidacja MST: %s\n",
                               validateMST(*g, mst.data(), mst.size()) ? "OK" : "BŁĄD");
                } else {
                    DynamicArray<long long> dist;   // dystanse
                    DynamicArray<int> pred;          // poprzedniki
                    bool ok;                         // Bellman: czy brak ujemnego cyklu
                    double dt;
                    if (A == DIJKSTRA) {
                        dist = DijkstraSP(*g, src, pred, dt);
                        ok   = true;
                    } else {
                        ok = BellmanFordSP(*g, src, dist, pred, dt);
                    }
                    printf("  czas (ms): %.3f\n", dt);
                    if (!ok)
                        printf("  Wykryto ujemny cykl!\n");
                    else {
                        for (int v = 0; v < dist.size(); ++v)
                            printf("  koszt do %d: %lld (pred=%d)\n",
                                   v, dist[v], pred[v]);
                    }
                    if (cfg.validate)
                        printf("  Walidacja SP: %s\n",
                               validateSP(*g, dist.data(), ins.V, src) ? "OK" : "BŁĄD");
                }
            }

            delete g; // sprzątanie reprezentacji
        }

        delete[] instances[0].edges;
        delete[] instances;
        return 0; // kończymy program w trybie testowym
    }

     // TRYB SYMULACYJNY — masowe generowanie instancji i mierzenie statystyka


    int runsPerGroup = cfg.instancesPerRun;                 // ile losowych instancji na (V,density)
    int groups       = cfg.repCount * cfg.algCount;          // liczba grup
    int totalGroups  = cfg.vertCount * cfg.densCount;        // ile kombinacji (V,density)
    int groupIdx     = 0;                                   // licznik postępu

    assert(groups <= 8);                                    // tablica csvFiles ma stały rozmiar 8

    //otwarcie plików CSV (jeśli mierzymy wiele instancji)
    FILE* csvFiles[8] = {nullptr};
    if (runsPerGroup > 1) {
        for (int ri = 0; ri < cfg.repCount; ++ri) {
            for (int ai = 0; ai < cfg.algCount; ++ai) {
                int gid = ri * cfg.algCount + ai;            // unikalny index grupy
                assert(gid < groups);
                char fn[128];
                snprintf(fn, sizeof(fn), "%s_%s_%s.csv",
                         cfg.csvPrefix,
                         reprToStr(cfg.reps[ri]),
                         algToStr(cfg.algorithms[ai]));
                csvFiles[gid] = fopen(fn, "w");
                fprintf(csvFiles[gid],
                        "V,gestosc,srednia_ms,mediana_ms,odchylenie_ms\n");
            }
        }
    }

    //tablice do sumowania czasów dla jednej kombinacji liczba wierzchołków-gęstość
    double** timesFlat = new double*[groups];  // timesFlat[gid][run] -> dt
    int*    timesCnt   = new int   [groups];   // licznik zapisanych runów
    for (int gid = 0; gid < groups; ++gid) {
        timesFlat[gid] = new double[runsPerGroup];
        timesCnt[gid]  = 0;
    }

     //Pre-alokacja WSZYSTKICH instancji, żeby uniknąć wpływu RNG/IO na pomiar
    int instanceCount = cfg.vertCount * cfg.densCount * runsPerGroup;
    Instance* instancesSim = new Instance[instanceCount];
    {
        int idxSim = 0;
        for (int vi = 0; vi < cfg.vertCount; ++vi)
            for (int di = 0; di < cfg.densCount; ++di)
                for (int run = 0; run < runsPerGroup; ++run) {
                    int ec;
                    Edge* e = generateRandomGraph(
                            cfg.vertices[vi], cfg.densities[di], rng, ec
                    );
                    instancesSim[idxSim++] = {cfg.vertices[vi],
                                              cfg.densities[di],
                                              run, e, ec};
                }
    }


     // Główna pętla eksperymentalna  (dla każdej pary V,density)
    {
        int idxSim = 0; // indeks w tablicy instancji
        for (int vi = 0; vi < cfg.vertCount; ++vi) {
            for (int di = 0; di < cfg.densCount; ++di) {
                // reset liczników czasów dla aktualnej grupy eksper.
                for (int gid = 0; gid < groups; ++gid)
                    timesCnt[gid] = 0;

               //ile losowych grafów dla tej kombinacji (V,d)
                for (int run = 0; run < runsPerGroup; ++run) {
                    Instance &ins = instancesSim[idxSim++];
                    int src = (cfg.problem == SP) ? int(rng() % ins.V) : 0;

                    //dwie reprezentacje
                    for (int ri = 0; ri < cfg.repCount; ++ri) {
                        Graph* g = cfg.reps[ri] == MATRIX
                                   ? static_cast<Graph*>(new MatrixGraph(ins.V))
                                   : static_cast<Graph*>(new ListGraph(ins.V));
                        // wypełniamy graf krawędziami
                        for (int k = 0; k < ins.edgeCount; ++k) {
                            auto &e = ins.edges[k];
                            g->addEdge(e.src, e.dest, e.weight);
                            if (cfg.problem == MST)
                                g->addEdge(e.dest, e.src, e.weight);
                        }

                        //petla po algorytmach
                        for (int ai = 0; ai < cfg.algCount; ++ai) {
                            int gid = ri * cfg.algCount + ai;
                            assert(gid < groups);

                            double dt; // zmierzony czas
                            if (cfg.algorithms[ai] == PRIM) {
                                PrimMST(*g, dt);
                            } else if (cfg.algorithms[ai] == KRUSKAL) {
                                KruskalMST(*g, dt);
                            } else if (cfg.algorithms[ai] == DIJKSTRA) {
                                DynamicArray<int> dummy;
                                DijkstraSP(*g, src, dummy, dt);
                            } else {
                                DynamicArray<long long> dummyD;
                                DynamicArray<int>       dummyP;
                                BellmanFordSP(*g, src, dummyD, dummyP, dt);
                            }
                            // zapisujemy czas do bufora
                            assert(timesCnt[gid] < runsPerGroup);
                            timesFlat[gid][timesCnt[gid]++] = dt;
                        }

                        delete g;
                    }
                }

                //liczenie statystyk
                if (runsPerGroup > 1) {
                    for (int gid = 0; gid < groups; ++gid) {
                        double* arr = timesFlat[gid];
                        sort_array(arr, runsPerGroup);    // dla mediany
                        double sum = 0;
                        for (int i = 0; i < runsPerGroup; ++i)
                            sum += arr[i];
                        double mean = sum / runsPerGroup;
                        double median = (runsPerGroup % 2)
                                        ? arr[runsPerGroup/2]
                                        : (arr[runsPerGroup/2 - 1] + arr[runsPerGroup/2]) * 0.5;
                        double sq = 0;                    // wariancja
                        for (int i = 0; i < runsPerGroup; ++i)
                            sq += (arr[i] - mean) * (arr[i] - mean);
                        double stddev = sqrt(sq / runsPerGroup);

                        FILE* f = csvFiles[gid];
                        fprintf(f, "%d,%d,%.3f,%.3f,%.3f\n",
                                cfg.vertices[vi],
                                cfg.densities[di],
                                mean, median, stddev);
                    }
                }

                // opcjonalne pokazanie postepu
                if (cfg.showProgress) {
                    printf("[Progress] %d/%d (V=%d, d=%d)\n",
                           ++groupIdx, totalGroups,
                           cfg.vertices[vi], cfg.densities[di]);
                }
            }
        }
    }

    //sprzątanie pamięci
    for (int i = 0; i < instanceCount; ++i)
        delete[] instancesSim[i].edges;
    delete[] instancesSim;
    for (int i = 0; i < groups; ++i)
        delete[] timesFlat[i];
    delete[] timesFlat;
    delete[] timesCnt;
    if (runsPerGroup > 1) {
        for (int i = 0; i < groups; ++i)
            if (csvFiles[i]) fclose(csvFiles[i]);
    }

    return 0;
}