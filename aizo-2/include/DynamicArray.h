#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

/*
    DynamicArray<T> –  uproszczony odpowiednik std::vector
     Bufor przechowywany jest w surowym wskaźniku `data_`.
     cap_  – aktualna pojemność tablicy (ile elementów *zmieści* się bez
                dalszej alokacji).
        sz_   – aktualna liczba wstawionych elementów.
  */
template<typename T>
class DynamicArray {
    T  *data_;  // wskaźnik na dynamiczną tablicę (nullptr gdy pusta)
    int cap_,   // pojemność
    sz_;    // rozmiar (liczba elementów)
public:
    //Konstruktor domyślny – pusta tablica
    DynamicArray(): data_(nullptr), cap_(0), sz_(0) {}

    // Destruktor – zwalnia bufor
    ~DynamicArray(){ delete[] data_; }


     //  Semantyka kopiowania i przenoszenia
    //  Blokowanie kopiowania: chcemy uniknąć płytkiej kopii wskaźnika
    DynamicArray(const DynamicArray&)            = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    //  Przenoszenie (move constructor)
    DynamicArray(DynamicArray&& o) noexcept
            : data_(o.data_), cap_(o.cap_), sz_(o.sz_)
    {
        o.data_ = nullptr;            // odcinamy źródło
        o.cap_  = o.sz_ = 0;
    }

    // zwolnij stary bufor i przejmij zasoby z `o`
    DynamicArray& operator=(DynamicArray&& o) noexcept
    {
        if (this != &o) {             // zabezpieczenie przed samoprzydziałem
            delete[] data_;           // zwolnienie własnego bufora
            data_ = o.data_; cap_ = o.cap_; sz_ = o.sz_;
            o.data_ = nullptr;        // wyzerowanie zewnętrznego obiektu
            o.cap_  = o.sz_  = 0;
        }
        return *this;
    }


    //   push() – dodaje element na koniec, powiększając bufor jeśli trzeba

    void push(const T &x)
    {
        if (sz_ == cap_) {            // brak miejsca --> realokacja
            int ncap = cap_ ? cap_ * 2 : 1;
            T *tmp = new T[ncap];
            for (int i = 0; i < sz_; ++i) tmp[i] = data_[i]; // kopiujemy elementy
            delete[] data_;
            data_ = tmp; cap_ = ncap;
        }
        data_[sz_++] = x;             // zapis elementu i inkrementacja rozmiaru
    }

    // Dostęp swobodny jak w std::vector::operator[] (bez sprawdzania zakresu)
    T& operator[](int i) { return data_[i]; }

    //Bieżący rozmiar tablicy
    int size() const { return sz_; }

    // Dostęp do surowego wskaźnika danych (przydatne np. w walidacji)
    T* data() { return data_; }
};

#endif // DYNAMICARRAY_H