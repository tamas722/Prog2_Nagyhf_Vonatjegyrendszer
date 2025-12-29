#include "jegy.hpp"
#include "normaljegy.h"
#include "diakjegy.h"
#include "nyugdijas.h"
#include "rokkantjegy.h"

const double Jegy::alapar = 450.0;

Jegy::Jegy(const String& vonatszam, String indulasihely, String erkezesi_hely, Datum indulasi_ido, Datum erkezesi_ido,
    int kocsi, int helyszam, Ember nev)
    : vonatszam(vonatszam), indulasihely(indulasihely), erkezesi_hely(erkezesi_hely), indulasi_ido(indulasi_ido),
    erkezesi_ido(erkezesi_ido), kocsi(kocsi), helyszam(helyszam), nev(nev) {
}

bool Jegy::vonatszam_egyezik(const Vonat& v, const String& szam)
{
    return v.getVonatszam() == szam;
}

bool Jegy::indulasihely_egyezik(const Vonat& v, const String& ind_hely)
{
    return v.getIndulasihely() == ind_hely;
}

bool Jegy::erkezesihely_egyezik(const Vonat& v, const String& erk_hely)
{
    return v.getErkezesihely() == erk_hely;
}

bool Jegy::indulasi_ido_egyezik(const Vonat& v, const Datum& ind_ido)
{
    return v.getIndulasi_ido() == ind_ido;
}

bool Jegy::erkezesi_ido_egyezik(const Vonat& v, const Datum& erk_ido)
{
    return v.getErkezesi_ido() == erk_ido;
}

Jegy* Jegy::beolvas(std::istream& is, Lista<Vonat>& vonat) {
    String vonatszam;
    String indulasihely;
    String erkezesi_hely;
    Datum indulasi_ido;
    Datum erkezesi_ido;

    size_t talalt_index = 0;
    bool hiba = false;
    do {
        try {
            hiba = false;
            beolvas_adat(vonatszam, is, vonat, Jegy::vonatszam_egyezik, "Kerem az azonosított! ", "Nem letezo vonatszam! Kerem adjon meg egy helyes vonatszamot!");

            bool talalt = false;
            for (size_t i = 0; i < vonat.meret_lekerdez(); i++) {
                Vonat& v = vonat[i];
                if (v.getVonatszam() == vonatszam) {
                    talalt_index = i;
                    talalt = true;
                    break;
                }
            }

            if (!talalt) {
                throw std::runtime_error("Nem talalhata megfelelo vonat!");
            }
        }
        catch (const std::runtime_error& e) {
            hiba = true;
            std::cout << "Hiba:" << e.what() << std::endl;
            is.clear();
        }
    } while (hiba);

    Vonat& v_talalt = vonat[talalt_index];

    indulasihely = v_talalt.getIndulasihely();
    erkezesi_hely = v_talalt.getErkezesihely();
    indulasi_ido = v_talalt.getIndulasi_ido();
    erkezesi_ido = v_talalt.getErkezesi_ido();

    Ember ember;
    ember.beolvas_nev(is);
    int helyszam = 0;
    int kocsiszam = 0;
    Lista<Kocsi>& kocsik = v_talalt.getKocsik();

    bool sikeres = false;
    do {
        std::cout << "Elerheto helyek:" << std::endl;
        for (size_t i = 0; i < kocsik.meret_lekerdez(); i++) {
            kocsik[i].helytomb_kiir();
        }

        std::cout << "Kerem adja meg a kocsi szamot: ";
        std::cin >> kocsiszam;
        std::cout << "Kerem adja meg a helyszamot: ";
        std::cin >> helyszam;

        try {
            kocsik[kocsiszam - 1].foglal_hely(helyszam);
            sikeres = true;
        }
        catch (const std::out_of_range& e) {
            std::cout << "Hiba:" << e.what() << std::endl;
            sikeres = false;
        }
        catch (const std::runtime_error& e) {
            std::cout << "Hiba:" << e.what() << std::endl;
            sikeres = false;
        }
    } while (!sikeres);

    Jegy* jegy = nullptr;
    try {
        if (ember.getRokkant().kisbetusit() == "igen") {
            jegy = new Rokkantjegy(vonatszam, indulasihely, erkezesi_hely, indulasi_ido, erkezesi_ido, kocsiszam, helyszam, ember);
        }
        else if (ember.getKor() >= 65) {
            jegy = new Nyugdijas(vonatszam, indulasihely, erkezesi_hely, indulasi_ido, erkezesi_ido, kocsiszam, helyszam, ember);
        }
        else if (ember.getKor() <= 25) {
            jegy = new Diakjegy(vonatszam, indulasihely, erkezesi_hely, indulasi_ido, erkezesi_ido, kocsiszam, helyszam, ember);
        }
        else {
            jegy = new NormalJegy(vonatszam, indulasihely, erkezesi_hely, indulasi_ido, erkezesi_ido, kocsiszam, helyszam, ember);
        }

        if (jegy == nullptr) {
            throw std::runtime_error("Nem található megfelelő jegytípus!");
        }

        jegy->kiir(std::cout);
    }
    catch (const std::runtime_error& e) {
        std::cout << "Hiba:" << e.what() << std::endl;
        delete jegy;
    }

    return jegy;
}


void Jegy::kiir(std::ostream& os) const
{
    os << "Vonatszam: " << vonatszam << std::endl;
    os << "Indulasi hely: " << indulasihely << std::endl;
    os << "Erkezesi hely: " << erkezesi_hely << std::endl;
    os << "Indulasi ido: " << indulasi_ido << std::endl;
    os << "Erkezesi ido: " << erkezesi_ido << std::endl;
    os << "Kocsi: " << kocsi << std::endl;
    os << "Helyszam: " << helyszam << std::endl;
    os << "Utas neve: " << nev.getNev() << std::endl;
    os << std::endl;
}

int Jegy::getindulasora() const
{
    return indulasi_ido.getOra();
}

int Jegy::getindulasperc() const
{
    return indulasi_ido.getPerc();
}

int Jegy::geterkezesora() const
{
    return erkezesi_ido.getOra();
}

int Jegy::geterkezesperc() const
{
    return erkezesi_ido.getPerc();
}

String Jegy::getrokkant() const
{
    return nev.getRokkant();
}

int Jegy::getkor() const
{
    return nev.getKor();
}

Jegy::Jegy(const Jegy& other)
    : vonatszam(other.vonatszam),
    indulasihely(other.indulasihely),
    erkezesi_hely(other.erkezesi_hely),
    indulasi_ido(other.indulasi_ido),
    erkezesi_ido(other.erkezesi_ido),
    kocsi(other.kocsi),
    helyszam(other.helyszam),
    nev(other.nev) {
}

Jegy& Jegy::operator=(const Jegy& other) {
    if (this != &other) {
        vonatszam = other.vonatszam;
        indulasihely = other.indulasihely;
        erkezesi_hely = other.erkezesi_hely;
        indulasi_ido = other.indulasi_ido;
        erkezesi_ido = other.erkezesi_ido;
        kocsi = other.kocsi;
        helyszam = other.helyszam;
        nev = other.nev;
    }
    return *this;
}
