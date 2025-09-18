#ifndef HEAP_H
#define HEAP_H

#include "Edge.h"         // Definicja struktury Edge z polem weight oraz ewentualnie innymi właściwościami krawędzi
#include <algorithm>      // Dla std::swap używanego przy przemieszczaniu elementów

/*
 MinHeap
  Prosty kopiec minimalny (min-heap) przechowujący obiekty typu Edge,
         sortujący je według pola weight (waga krawędzi).

 Implementacja oparta jest na dynamicznej tablicy, która automatycznie
 powiększa swoją pojemność przez mnożenie przez 2, gdy zabraknie miejsca.
 */
class MinHeap {
    Edge *h_;     // Wskaźnik na dynamiczną tablicę elementów kopca
    int cap_;     // Aktualna pojemność tablicy h_
    int sz_;      // Liczba elementów aktualnie w kopcu

public:
    /*
     Konstruktor domyślny - tworzy pusty kopiec o zerowej pojemności
     */
    MinHeap(): h_(nullptr), cap_(0), sz_(0) {}

    /*
     Destruktor - zwalnia pamięć zaalokowaną dla tablicy
     */
    ~MinHeap(){ delete[] h_; }

    /*
     Sprawdza, czy kopiec jest pusty
     return true jeśli nie ma żadnych elementów (sz_ == 0)
     */
    bool empty() const { return sz_ == 0; }

    /*
     Wstawia nową krawędź do kopca i przywraca własność kopca
     Stała referencja do dodawanej krawędzi

     Jeśli tablica jest pełna, rezerwujemy nową o dwukrotnie większej
     pojemności (lub 1 przy pierwszym przydziale) i kopiujemy istniejące
     elementy.
     Następnie wstawiamy e na koniec tablicy i przeciągamy w górę,
     dopóki rodzic ma większą wagę.
     */
    void push(const Edge &e) {
        // Jeżeli nie ma miejsca, alokujemy większą tablicę
        if (sz_ == cap_) {
            int ncap = cap_ ? cap_ * 2 : 1;
            Edge *tmp = new Edge[ncap];
            for (int i = 0; i < sz_; ++i)
                tmp[i] = h_[i];    // Kopiujemy stare elementy
            delete[] h_;
            h_ = tmp;
            cap_ = ncap;
        }
        // Wstawiamy nowy element na koniec (pozycja i = sz_)
        int i = sz_++;
        h_[i] = e;
        // Przywracamy własność kopca (przeciąganie w górę)
        while (i > 0) {
            int p = (i - 1) / 2;  // indeks rodzica
            if (h_[p].weight <= h_[i].weight)
                break;            // jeśli waga rodzica jest mniejsza lub równa, stop
            std::swap(h_[p], h_[i]);  // zamiana z rodzicem
            i = p;                    // kontynuujemy od pozycji rodzica
        }
    }

    /*
     Usuwa i zwraca krawędź o najmniejszej wadze (korzeń kopca)
      Procedura:
     1. Zapisujemy korzeń (h_[0]) jako rezultat.
     2. Przenosimy ostatni element w miejsce korzenia i zmniejszamy rozmiar.
     3. Przywracamy własność kopca (sift-down) – porównujemy z dziećmi,
       zamieniamy z najmniejszym aż do osiągnięcia własności kopca.
     */
    Edge pop() {
        // Zapisujemy najmniejszy element
        Edge ret = h_[0];
        // Przenosimy ostatni element na korzeń
        h_[0] = h_[--sz_];
        // Przywracanie kopca od korzenia w dół
        int i = 0;
        while (true) {
            int l = 2 * i + 1;      // lewy syn
            int r = 2 * i + 2;      // prawy syn
            int m = i;              // indeks najmniejszego spośród i, l, r
            if (l < sz_ && h_[l].weight < h_[m].weight)
                m = l;
            if (r < sz_ && h_[r].weight < h_[m].weight)
                m = r;
            if (m == i)
                break;              // własność kopca spełniona
            std::swap(h_[i], h_[m]);  // zamiana z m-tym
            i = m;                    // kontynuacja od nowej pozycji
        }
        return ret;
    }
};

#endif // HEAP_H
