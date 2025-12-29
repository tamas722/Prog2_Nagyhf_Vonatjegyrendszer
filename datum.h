#ifndef DATUM_H
#define DATUM_H
#include <iostream>
#include <sstream>
#include "memtrace.h"
#include "string5.h"
class Datum
{
    int ev;
    int honap;
    int nap;
    int ora;
    int perc;
public:

    /**
    * @brief Alapértelmezett konstruktor.
    *
    * Létrehoz egy üres vagy alapértékekkel inicializált dátumot.
    */
    Datum();

    /**
     * @brief Paraméteres konstruktor.
     *
     * @param ev Az év.
     * @param honap A hónap (1-12).
     * @param nap A nap (1-31).
     * @param ora Az óra (0-23).
     * @param perc A perc (0-59).
     */
    Datum(int ev, int honap, int nap, int ora, int perc);


    /**
    * @brief Az év lekérdezése.
    * 
    * @return Az év értéke.
    */
    int getEv() const;

    /**
     * @brief A hónap lekérdezése.
     * 
     * @return A hónap értéke.
     */
    int getHonap() const;

    /**
     * @brief A nap lekérdezése.
     * 
     * @return A nap értéke.
     */
    int getNap() const;

    /**
     * @brief Az óra lekérdezése.
     * 
     * @return Az óra értéke.
     */
    int getOra() const;

    /**
     * @brief A perc lekérdezése.
     * 
     * @return A perc értéke.
     */
    int getPerc() const;

    /**
     * @brief Az év beállítása.
     * 
     * @param ev Az új év értéke.
     */
    void setEv(int ev);

    /**
     * @brief A hónap beállítása.
     * 
     * @param ho Az új hónap értéke (1-12).
     */
    void setHonap(int ho);

    /**
     * @brief A nap beállítása.
     * 
     * @param nap Az új nap értéke (1-31).
     */
    void setNap(int nap);

    /**
     * @brief Az óra beállítása.
     * 
     * @param ora Az új óra értéke (0-23).
     */
    void setOra(int ora);

    /**
     * @brief A perc beállítása.
     * 
     * @param perc Az új perc értéke (0-59).
     */
    void setPerc(int perc);

    /**
     * @brief Összehasonlító operátor kisebb vizsgálathoz.
     * 
     * @param other A másik Datum objektum.
     * @return Igaz, ha az aktuális példány kisebb, mint a másik.
     */
    bool operator<(const Datum&) const;

    /**
    * @brief Összehasonlító operátor nagyobb vizsgálathoz.
    * 
    * @param other A másik Datum objektum.
    * @return Igaz, ha az aktuális példány nagyobb, mint a másik.
    */
    bool operator>(const Datum&) const;

    /**
    * @brief Egyenlőségvizsgáló operátor.
    * 
    * @param other A másik Datum objektum.
    * @return Igaz, ha a két objektum megegyezik.
    */
    bool operator==(const Datum&) const;

    /**
    * @brief Konstruktor, amely egy dátumot hoz létre egy karakterlánc alapján.
    *
    * A konstruktor egy dátum objektumot hoz létre a megadott karakterláncból, amelyet
    * az adott formátum alapján dolgoz fel.
    *
    * @param datumString A dátumot tartalmazó karakterlánc, amelyet a konstruktor feldolgoz.
    */
    Datum(const String& datumString);

    /**
    * @brief Másoló konstruktor, amely egy másik Datum objektumot hoz létre.
    *
    * A másoló konstruktor egy új Datum objektumot hoz létre úgy, hogy
    * átmásolja egy meglévő Datum objektum értékeit.
    *
     * @param other A másoló konstruktor paramétere, amely a másolandó Datum objektumot tartalmazza.
    */
    Datum& operator=(const Datum& other);

    /**
    * @brief Másoló rendelkező operátor, amely egy másik Datum objektumot rendel hozzá.
    *
    *
    * @param other A másoló rendelkező operátor paramétere, amely a másolandó Datum objektumot tartalmazza.
    * @return Datum& A jelenlegi objektum referenciáját adja vissza, hogy láncolhatóak legyenek az operációk.
    */
    Datum(const Datum& other);
};

/**
 * @brief Kimeneti operátor egy Datum objektum szöveges kiírásához.
 * 
 * @param os A kimeneti folyam (pl. std::cout).
 * @param t A kiírandó Datum objektum.
 * @return A kimeneti folyam referencia.
 */
std::ostream& operator<<(std::ostream& os, const Datum& t);

/**
 * @brief Bemeneti operátor egy Datum objektum adatainak beolvasásához.
 * 
 * @param is A bemeneti folyam (pl. std::cin).
 * @param d A beolvasott adatokat tároló Datum objektum.
 * @return A bemeneti folyam referencia.
 */
std::istream& operator>>(std::istream& is, Datum& d);

#endif
