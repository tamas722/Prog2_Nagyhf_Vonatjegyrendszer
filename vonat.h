#ifndef VONAT_H
#define VONAT_H
#include <iostream>
#include <fstream>
#include <sstream>
#include "memtrace.h"
#include "string5.h"
#include "datum.h"
#include "kocsi.h"
#include "lista.hpp"

class Vonat
{
    String vonatszam;
    String indulasihely;
    String erkezesihely;
    Datum indulasi_ido;
    Datum erkezesi_ido;
    int kocsiszam;
    int helyekszama;
    Lista<Kocsi> kocsik;
public:

    Lista<Kocsi>& getKocsik() { return kocsik; };

    /**
     * @brief Alapértelmezett konstruktor.
     *
     * Létrehoz egy üres vagy alapértékekkel rendelkező vonat objektumot.
     */
    Vonat();

    /**
     * @brief Paraméteres konstruktor egy vonat adatainak inicializálásához.
     *
     * @param vonatszam A vonat azonosító száma (pl. IC123).
     * @param indulasihely Az indulási hely megnevezése.
     * @param erkezesihely Az érkezési hely megnevezése.
     * @param indulasi_ido A vonat indulási ideje.
     * @param erkezesi_ido A vonat érkezési ideje.
     * @param kocsiszam A vonathoz tartozó kocsik száma.
     */
    Vonat(String vonatszam, String indulasihely, String erkezesihely, Datum indulasi_ido, Datum erkezesi_ido, int kocsiszam, int helyekszama);

    /**
    * @brief Adatok beolvasása bemeneti folyamról.
    *
    * @param is A bemeneti folyam, például std::cin vagy fájlfolyam.
    */
    void beolvas(std::istream& is);

    /**
     * @brief Adatok kiírása kimeneti folyamra.
     *
     * @param os A kimeneti folyam, például std::cout vagy fájlfolyam.
     */
    void kiir(std::ostream& os) const;
    static void cout_kiir(Vonat const& vonat) { vonat.kiir(std::cout); }

    /**
     * @brief Ellenőrzi, hogy a vonatszám formailag helyes-e.
     *
     * @param vonatszam A vizsgálandó vonatszám.
     * @return Igaz, ha a vonatszám formailag megfelelő, egyébként hamis.
     */
    bool ervenyes_vonatszam(const String& vonatszam) const;

    /**
     * @brief Ellenőrzi, hogy az indulási és érkezési idő érvényes-e.
     *
     * @param indulasi_ido Az indulási idő.
     * @param erkezesi_ido Az érkezési idő.
     * @return Igaz, ha az indulási idő korábbi, mint az érkezési idő.
     */
    bool ervenyes_datum(const Datum& indulasi_ido, const Datum& erkezesi_ido) const;

    /**
     * @brief Két vonat objektum egyenlőségét vizsgálja.
     *
     * @param other A másik vonat objektum.
     * @return Igaz, ha a két vonat azonos adatokkal rendelkezik.
     */
    bool operator==(const Vonat& other) const;

    int getKocsiszam() const;
    int getHelyekszama() const;
    const String& getVonatszam() const;
    const String& getIndulasihely() const;
    const String& getErkezesihely() const;
    const Datum& getIndulasi_ido() const;
    const Datum& getErkezesi_ido() const;
    Vonat(const Vonat& other);
    bool helyeknem_egyenlo(const String& indulasihely, const String& erkezehely) const;
    static void beolvas_fajlbol(const char* fajlNev, Lista<Vonat>& vonatok);

};
std::ostream& operator<<(std::ostream& os, const Vonat& v);
#endif
