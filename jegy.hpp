#ifndef JEGY_H
#define JEGY_H
#include "memtrace.h"
#include "string5.h"
#include "datum.h"
#include "ember.h"
#include "vonat.h"
#include "lista.hpp"
#include "kocsi.h"


class Jegy {
    String vonatszam;
    String indulasihely;
    String erkezesi_hely;
    Datum indulasi_ido;
    Datum erkezesi_ido;
    int kocsi;
    int helyszam;
    Ember nev;
protected:
    static const double alapar;
public:
    template<typename T, typename H>
    static void beolvas_adat(T& adat, std::istream& is, Lista<Vonat>& vonat, H kereso_fugg, const String& beker_uzenet, const String& hibauzenet) {
        bool ertek = true;
         do {
            if (&is == &std::cin)
                std::cout << beker_uzenet;

            is >> adat;
            try
            {
                vonat.keres(kereso_fugg, adat);
                break;
            }
            catch (const std::exception&)
            {
                ertek = false;
                std::cout << hibauzenet << std::endl;
            }
         } while (!ertek);
        std::cin.ignore();
    }

    virtual ~Jegy() = default;
    
    /**
     * @brief Paraméteres konstruktor egy utazás létrehozására.
     *
     * @param vonatszam A vonat azonosító száma.
     * @param indulasihely Az indulási hely megnevezése.
     * @param erkezesi_hely Az érkezési hely megnevezése.
     * @param indulasi_ido Az indulás időpontja.
     * @param erkezesi_ido Az érkezés időpontja.
     * @param nev Az utas neve.
     * @param helyszam A lefoglalandó hely száma.
     */
    Jegy(const String& vonatszam, String indulasihely, String erkezesi_hely, Datum indulasi_ido, Datum erkezesi_ido,
        int kocsi, int helyszam, Ember nev);


    /**
     * @brief Visszaadja az utazás árát.
     *
     * Az ár függ az utas korától és attól, hogy rokkant kedvezményt vesz-e igénybe.
     *
     * @param kor Az utas életkora.
     * @param rokkant Igaz, ha az utas rokkant kedvezményre jogosult, egyébként hamis.
     * @return Az utazás ára forintban.
     */
    virtual double kiszamolAr() const = 0;
    /**
     * @brief Kiírja az utazás adatait.
     */
    virtual void kiir(std::ostream& os) const = 0;
    static void cout_ptr_kiir(Jegy* jegy) { jegy->kiir(std::cout); }

    static Jegy* beolvas(std::istream& is, Lista<Vonat>& vonat);

    static bool vonatszam_egyezik(const Vonat& v, const String& szam);

    static bool indulasihely_egyezik(const Vonat& v, const String& ind_hely);

    static bool erkezesihely_egyezik(const Vonat& v, const String& erk_hely);

    static bool indulasi_ido_egyezik(const Vonat& v, const Datum& ind_ido);

    static bool erkezesi_ido_egyezik(const Vonat& v, const Datum& erk_ido);

    Jegy(const Jegy& other);
    Jegy& operator=(const Jegy& other);
    int getindulasora() const;
    int getindulasperc() const;
    int geterkezesora() const;
    int geterkezesperc() const;
    String getrokkant() const;
    int getkor() const;
};

#endif
