#ifndef UNIONFIND_H
#define UNIONFIND_H

/*
Struktura Union-Find:
kompresją ścieżki (path compression) oraz łączeniem według rangi (union by rank).
 */
class UF {
    int n_;         //Liczba elementów w strukturze (indeksowanych 0..n_-1)
    int *parent_;   // Tablica rodziców: parent_[i] wskazuje element nadrzędny lub sam siebie
    int *rank_;     // Tablica rang (przybliżona wysokość drzew reprezentantów)

public:
    /*
     Konstruktor - inicjalizuje strukturę dla n elementów.
     Każdy element jest początkowo w swoim własnym zbiorze.
     n - Liczba obsługiwanych elementów
     */
    UF(int n)
            : n_(n)
    {
        parent_ = new int[n_];
        rank_   = new int[n_];
        for (int i = 0; i < n_; ++i) {
            parent_[i] = i;  // Każdy element jest własnym przedstawicielem (root)
            rank_[i]   = 0;  //Ranga początkowa = 0
        }
    }

    /*
     Destruktor - zwalnia pamięć zaalokowaną dla tablic parent_ i rank_
     */
    ~UF() {
        delete[] parent_;
        delete[] rank_;
    }

    /*
     Znajduje przedstawiciela (reprezentanta) zbioru zawierającego x,
     z jednoczesną kompresją ścieżki (path compression).
     x - indeks elementu
     zwraca indeks reprezentanta zbioru
     */
    int find(int x) {
        if (parent_[x] == x)
            return x;  // Jeśli x jest rootem, zwracamy x
        // W przeciwnym razie rekurencyjnie znajdujemy root i kompresujemy ścieżkę
        return parent_[x] = find(parent_[x]);
    }

    /*
    Łączy zbiory zawierające elementy x i y.
    Wykorzystuje heurystykę łączenia według rangi (union by rank).
    x - Indeks pierwszego elementu
    y - Indeks drugiego elementu
    return true jeśli zbiory były różne i zostały połączone,
        false jeśli już należały do tego samego zbioru
     */
    bool unite(int x, int y) {
        int rx = find(x);
        int ry = find(y);
        if (rx == ry)
            return false;  //Już w tym samym zbiorze, brak łączenia

        // Łączymy drzewo o niższej randze pod drzewo o wyższej randze
        if (rank_[rx] < rank_[ry]) {
            parent_[rx] = ry;
        } else if (rank_[ry] < rank_[rx]) {
            parent_[ry] = rx;
        } else {
            parent_[ry] = rx;  // Rangi równe – wybieramy rx jako nowy root
            rank_[rx]++;      // Zwiększamy rangę nowego roota
        }
        return true;
    }
};

#endif // UNIONFIND_H
