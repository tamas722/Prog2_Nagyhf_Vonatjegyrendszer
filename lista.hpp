#ifndef LISTA_HPP
#define LISTA_HPP
#include <iostream>
#include <fstream>
#include <sstream>
#include "memtrace.h"

template <typename T>
class Lista {
private:
    struct Node {
        T adat;
        Node* kov;
        Node(T adat, Node* kov = nullptr) : adat(adat), kov(kov) {}
    };
    Node* fej;
    size_t meret = 0;
public:
    Lista() : fej(nullptr) {}
    virtual ~Lista() { torol(); }

    size_t meret_lekerdez() const {
        return meret;
    }

    void beszur(const T& ujadat) {
        Node* uj = new Node(ujadat, fej);
        fej = uj;
        meret++;
    }


    void beszur_vege(const T& elem) {
        Node* uj = new Node(elem, nullptr);
        if (!fej) {
            fej = uj;
        }
        else {
            Node* p = fej;
            while (p->kov) p = p->kov;
            p->kov = uj;
        }
        meret++;
    }

    void torol() {
        if (fej == nullptr)
            return;

        while (fej != nullptr) {
            Node* temp = fej;
            fej = fej->kov;
            delete temp;
        }
        meret = 0; 
    }

    
    template<typename F>
    void for_each(F func) {
        for (Node* akt = fej; akt != nullptr; akt = akt->kov) {  /*https://www.youtube.com/watch?v=wAim_AF562o&list=PL4NEsmr7L1aOG6gYSGUm82Homtxc_FXlt&index=6*/
            func(akt->adat);
        }
    }

    T& operator[](size_t index) {
        if (index >= meret) {
            throw std::out_of_range("Ervenytelen index!");
        }
        Node* akt = fej;
        for (size_t i = 0; i < index; i++) {
            akt = akt->kov;
        }
        return akt->adat;
    }

    T& operator[](size_t index) const {
        if (index >= meret) {
            throw std::out_of_range("Ervenytelen index!");
        }
        Node* akt = fej;
        for (size_t i = 0; i < index; i++) {
            akt = akt->kov;
        }
        return akt->adat;
    }


    void exportal_fajlba(const std::string& fajlnev) const {
        std::ofstream fajl(fajlnev);
        if (!fajl.is_open()) {
            std::cerr << "Nem sikerült megnyitni a fajlt: " << fajlnev << std::endl;
            return;
        }

        Node* akt = fej;
        while (akt != nullptr) {
            fajl << akt->adat;  
            akt = akt->kov;
        }

        fajl.close();
        std::cout << "Sikeres exportalas!" << std::endl;
    }


    T& keres(const T& pred) {
        Node* akt = fej;
        while (akt != nullptr) {
            if (pred == akt->adat) {
                return (akt->adat);
            }
            akt = akt->kov;
        }
        throw std::runtime_error("Nincsen az adott parameterekre talalat!");
    }

    template<typename Pred, typename H>
    T& keres(Pred pred, const H& ertek) {
        Node* akt = fej;
        while (akt != nullptr) {
            if (pred(akt->adat, ertek)) {
                return (akt->adat);
            }
            akt = akt->kov;
        }
        throw std::runtime_error("Nincsen az adott parameterekre talalat!");
    }

    template<typename Predek, typename Hl>
    Lista<T> keres_mindet(Predek pred, const Hl& ertek) const{
        Lista<T> talalatok;
        for (Node* akt = fej; akt != nullptr; akt = akt->kov) {
            if (pred(akt->adat, ertek)) {
                talalatok.beszur(akt->adat);
            }
        }
        return talalatok;
    }

};

template<typename T>
class HeterogenLista : public Lista<T*> {
public:
    using Lista<T*>::Lista; 

    ~HeterogenLista() override {
        for (size_t i = 0; i < this->meret_lekerdez(); ++i) {
            delete (*this)[i];
        }
    }
};


#endif
