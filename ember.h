#ifndef EMBER_H
#define EMBER_H
#include "memtrace.h"
#include "string5.h"
class Ember
{
    String nev;
    int kor;
    String rokkant;

    /**
     * @brief Ellenőrzi, hogy a név érvényes-e.
     *
     * A név nem lehet üres és nem tartalmazhat érvénytelen karaktereket.
     *
     * @param nev Az ellenőrizendő név.
     * @throw IllegalAdat ha a név érvénytelen.
     */
    static void nevValid(const String& nev);

    /**
     * @brief Ellenőrzi, hogy a kor érvényes-e.
     *
     * A kor csak pozitív szám lehet, általában 0 és 120 év között.
     *
     * @param kor Az ellenőrizendő kor.
     * @throw IllegalAdat ha a kor érvénytelen.
     */
    static void korValid(int kor);

    /**
     * @brief Ellenőrzi, hogy a rokkantsági státusz érvényes-e.
     *
     * A rokkantsági státuszt általában igen/nem formában kell megadni.
     *
     * @param rokkant A rokkantsági státuszt tartalmazó szöveg.
     * @throw IllegalAdat ha a rokkantsági státusz érvénytelen.
     */
    static void rokkantValid(const String& rokkant);

public:


    Ember();
    /**
     * @brief Paraméteres konstruktor egy ember példányosítására.
     *
     * @param nev A személy neve.
     * @param kor A személy életkora.
     * @param rokkant A személy rokkantsági státusza (általában 0 vagy 1, vagy "igen"/"nem").
     */
    Ember(String nev, int kor, String rokkant);

    /**
     * @brief Visszaadja a személy nevét.
     *
     * @return A név szöveges formában.
     */
    String getNev() const;

    /**
     * @brief Visszaadja a személy korát.
     *
     * @return A kor egész számként.
     */
    int getKor() const;

    /**
     * @brief Visszaadja a személy rokkantsági státuszát.
     *
     * @return A rokkantsági státusz szöveges formában.
     */
    String getRokkant() const;

    void beolvas_nev(std::istream& is);

    Ember(const Ember& other);

    // Értékadó operátor
    Ember& operator=(const Ember& other);
};


std::ostream& operator<<(std::ostream& os, const Ember& ember);
#endif
