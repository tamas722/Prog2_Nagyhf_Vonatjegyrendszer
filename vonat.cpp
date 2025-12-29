#include "vonat.h"
#include "string5.h"
#include "datum.h"
#include "lista.hpp"

Vonat::Vonat():
    vonatszam(""),
    indulasihely(""),
    erkezesihely(""),
    indulasi_ido(),
    erkezesi_ido(),
    kocsiszam(0),
    helyekszama(0) {}

Vonat::Vonat(String vonatszam, String indulasihely, String erkezesihely,Datum indulasi_ido, Datum erkezesi_ido, int kocsiszam, int helyekszama)
    : vonatszam(vonatszam), indulasihely(indulasihely), erkezesihely(erkezesihely),
    indulasi_ido(indulasi_ido), erkezesi_ido(erkezesi_ido), kocsiszam(kocsiszam),
    helyekszama(helyekszama){
    for (int i = 0; i < kocsiszam; ++i) {
        kocsik.beszur_vege(Kocsi(i + 1, helyekszama));
    }
}

void Vonat::beolvas(std::istream& is)
{
    bool nev_helyes = true;
    do {
        nev_helyes = true;
        std::cout << "Vonatszam: ";
        try {
            is >> vonatszam;
            ervenyes_vonatszam(vonatszam);
        }
        catch (const std::invalid_argument& e) {
            nev_helyes = false;
            std::cout << "Hiba: "<<e.what() << std::endl;
            is.clear();
        }
    } while (!nev_helyes);

    bool bekert_varos = true;
    do {
        bekert_varos = true;
        std::cout << "Indulasi hely: ";
        is >> indulasihely;

        std::cout << "Erkezesi hely: ";
        is >> erkezesihely;

        try {
            helyeknem_egyenlo(indulasihely, erkezesihely); 
        }
        catch (const std::invalid_argument& e) {
            bekert_varos = false;
            std::cout <<"Hiba"<<e.what() << std::endl;
            is.clear(); 
        }
    } while (!bekert_varos);
    

    do {
        bool datum_helyes = true;
        do {
            std::cout << "Indulasi ido (ev.honap.nap ora:perc): ";
            try {
                is >> indulasi_ido;
            }
            catch (const std::invalid_argument& e) {
                datum_helyes = false;
                std::cout << "Hibas:"<< e.what()<<std::endl;
            }
        } while (!datum_helyes);


        do {
            datum_helyes = true;
            std::cout << "Erkezesi ido (ev.honap.nap ora:perc): ";

            try {
                is >> erkezesi_ido;
            }
            catch (const std::invalid_argument& e)
            {
                datum_helyes = false;
                std::cout << "Hiba:"<<e.what()<<std::endl;
            }
        } while (!datum_helyes);

        if (!ervenyes_datum(indulasi_ido, erkezesi_ido)) {
            std::cout << "Az erkezesi ido nem lehet korabbi, mint az indulasi ido es nem egyezhetnek meg!"<<std::endl;
        }
    } while (!ervenyes_datum(indulasi_ido, erkezesi_ido));
    std::cout << "Kocsik szama: ";
    is >> kocsiszam;
    std::cout << "Helyek szama:";
    is >> helyekszama;
    
  
    for (int i = 0; i < kocsiszam; ++i) {
        kocsik.beszur_vege(Kocsi(i + 1, helyekszama));
    }
    
    kiir(std::cout);
}


void Vonat::kiir(std::ostream& os) const {
    os << std::endl;
    os << "Vonatszam: " << vonatszam << std::endl;
    os << "Indulas helye: " << indulasihely << std::endl;
    os << "Erkezes helye: " << erkezesihely << std::endl;
    os << "Indulas ideje: " << indulasi_ido << std::endl;
    os << "Erkezes ideje: " << erkezesi_ido << std::endl;
    os << "Kocsik szama: " << kocsiszam << std::endl;
    os << "Helyek szama:" << helyekszama << std::endl;
    os << std::endl;
}


Vonat::Vonat(const Vonat& masik) {
    vonatszam = masik.vonatszam;
    indulasihely = masik.indulasihely;
    erkezesihely = masik.erkezesihely;
    indulasi_ido = masik.indulasi_ido;
    erkezesi_ido = masik.erkezesi_ido;
    kocsiszam = masik.kocsiszam;
    helyekszama = masik.helyekszama;

    for (size_t i = 0; i < masik.kocsik.meret_lekerdez(); i++) {
        kocsik.beszur(masik.kocsik[i]);
    }
}

bool Vonat::ervenyes_vonatszam(const String& vntszam) const {
    if (vonatszam.size() != 6) {
        throw std::invalid_argument("Hibas vonatszam! A vonatszam csak betukbol vagy szamokbol allhat es 6 karakter hosszu kell legyen!");
    }
    for (size_t i = 0; i < 6; i++) {
        char karakter = vntszam[i];
        if (!((karakter >= 'A' && karakter <= 'Z') || (karakter >= 'a' && karakter <= 'z') || (karakter >= '0' && karakter<= '9'))) {
            throw std::invalid_argument("Nem megfelelo karakter");
        }
    }
    return true;
}

bool Vonat::helyeknem_egyenlo(const String& indhely, const String& erkhely) const
{
    if (indhely.size() != erkhely.size())
    {
        return true;
    }
    else if (indhely == erkhely)
    {
        throw std::invalid_argument("A varosok nem egyezhetnek meg!");
    }
    return true;
}
bool Vonat::ervenyes_datum(const Datum& indulas, const Datum& erkezes) const
{
    return (indulas < erkezes) && !(indulas == erkezes);
}


bool Vonat::operator==(const Vonat& masik) const {
    return vonatszam == masik.vonatszam;
}


int Vonat::getKocsiszam() const
{
    return kocsiszam;
}
int Vonat::getHelyekszama() const
{
    return helyekszama;
}

const String& Vonat::getVonatszam() const
{
    return vonatszam;
}
const String& Vonat::getIndulasihely() const
{
    return indulasihely;
}
const String& Vonat::getErkezesihely() const
{
    return erkezesihely;
}
const Datum& Vonat::getIndulasi_ido() const
{
    return indulasi_ido;
}

const Datum& Vonat::getErkezesi_ido() const
{
    return erkezesi_ido;
}

void Vonat::beolvas_fajlbol(const char* fajlNev, Lista<Vonat>& vonatok) {
    std::ifstream file(fajlNev);
    if (!file.is_open()) {
        std::cout << "Nem sikerult megnyitni a fajlt!" << std::endl;
        return;
    }

    String sor;
    char ch;
    while (file.get(ch)) {
        if (ch != '\n') {
            sor = sor + ch;
        }
        else {
            
                String eredmenyek[7];
                int eredmenyek_szama = 0;
                sor.split(',', eredmenyek, eredmenyek_szama);
                if (eredmenyek_szama == 7) {
                    Vonat ujVonat;

                    ujVonat.vonatszam = eredmenyek[0];
                    ujVonat.indulasihely = eredmenyek[1];
                    ujVonat.erkezesihely = eredmenyek[2];
                    ujVonat.indulasi_ido = eredmenyek[3];
                    ujVonat.erkezesi_ido = eredmenyek[4];
                    ujVonat.kocsiszam = eredmenyek[5].int_konvert();
                    ujVonat.helyekszama = eredmenyek[6].int_konvert();
                    for (int i = 0; i < ujVonat.kocsiszam; ++i) {
                        ujVonat.kocsik.beszur(Kocsi(i + 1, ujVonat.helyekszama));
                    }
                    vonatok.beszur(ujVonat);
                }
                else {
                    std::cout << "Hibas sor (nem 7 mezo): '" << sor << std::endl;
                }

            sor = String();
        }
    }
    std::cout << "Sikeres  fajl beolvasas"<<std::endl;
    file.close();
}



std::ostream& operator<<(std::ostream& os, const Vonat& v) {
    os << v.getVonatszam() << ","
        << v.getIndulasihely() << ","
        << v.getErkezesihely()<< ","
        << v.getIndulasi_ido() << ","
        << v.getErkezesi_ido() << ","
        << v.getKocsiszam() << ","
        << v.getHelyekszama() << "\n";
    return os;
}

