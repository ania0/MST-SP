#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

typedef enum { MST, SP } Problem;
typedef enum { PRIM, KRUSKAL, DIJKSTRA, BELLMANFORD } Algorithm;
typedef enum { MATRIX, LIST } Representation;

typedef struct {
    bool fromFile; //czy graf ma byc wczytywany z pliku
    char filename[256]; //nazwa pliku

    Problem problem; //rodzaj problemu: MST czy SP
    int vertices[7], vertCount; //liczba wierzcholkow
    int densities[3], densCount; //gestosci grafow
    int instancesPerRun; //ile instancji
    Algorithm algorithms[4]; int algCount; //wybor algorytmow
    Representation reps[2]; int repCount; //wybor reprezentacji - czy macierz, czy lista
    bool showGraph; //czy pokazac wczytany/wygenerowany graf
    bool showProgress; //czy pokazywac postep
    int fullOutputLimit; //limit wypisywanych wynikow
    char csvPrefix[64]; //prefix dla plikow csv
    bool useSeed; //czy wykorzystywac seed do generowania grafow
    unsigned seed; //seed do generacji grafow
    bool validate; //czy sprawdzac poprawnosc
    bool simulationMode; //czy jest to tryb symulacyjny
    int startVertex;

} Config;

bool parseConfig(const char *path, Config *cfg);

#endif // CONFIG_H
