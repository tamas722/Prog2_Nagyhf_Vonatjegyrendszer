#include "iostream"
#include "datum.h"

Datum::Datum() : ev(2025), honap(10), nap(10), ora(10), perc(10) {}

Datum::Datum(int ev, int honap, int nap, int ora, int perc): ev(ev), honap(honap), nap(nap), ora(ora), perc(perc) {
    int tomb[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    
    if ((ev % 4 == 0 && ev % 100 != 0) || (ev % 400 == 0)) {
        tomb[1] = 29;
    }
    if (ev < 0)
    {
        throw std::invalid_argument("Nem megfelelo ev szam");
    }
    if (honap < 1 || honap > 12)
    {
        throw std::invalid_argument("Nem megfelelo honap szam");
    } else if (nap < 1 || nap > tomb[honap - 1])
    {
        throw std::invalid_argument("Nem feglelo napszam");
    }
    else if (ora < 0 || ora>23)
    {
        throw std::invalid_argument("Nem megfelelo ora");
    }
    else if (perc < 0 || perc>59)
    {
        throw std::invalid_argument("Nem megfelelo perc");
    }
    
}

int Datum::getEv()const { return ev; }
int Datum::getHonap() const { return honap; }
int Datum::getNap()const { return nap; }
int Datum::getOra()const { return ora; }
int Datum::getPerc()const { return perc; }

void Datum::setEv(int e){ this->ev = e; }
void Datum::setHonap(int h) { this->honap=h; }
void Datum::setNap(int n) { this->nap=n; }
void Datum::setOra(int o) { this->ora = o; }
void Datum::setPerc(int p) { this->perc = p; }

bool Datum::operator<(const Datum& masik) const
{
        if (ev != masik.ev) return ev < masik.ev;
        if (honap != masik.honap) return honap < masik.honap;
        if (nap != masik.nap) return nap < masik.nap;
        if (ora != masik.ora) return ora < masik.ora;
        return perc < masik.perc;
}

bool Datum::operator>(const Datum& masik) const
{
    return masik < *this;
}

bool Datum::operator==(const Datum& d) const
{
    return ev == d.ev && honap == d.honap && nap == d.nap && ora == d.ora && perc ==d.perc;
}


std::ostream& operator<<(std::ostream& os, const Datum& t)
{
    os << t.getEv() << "." << t.getHonap() << "." << t.getNap() << " " << t.getOra() << ":" << t.getPerc();
    return os;
}

std::istream& operator>>(std::istream& is, Datum& d) {
    int ev, honap, nap, ora, perc;
    char pont1, pont2, kettospont;

    is >> ev >> pont1 >> honap >> pont2 >> nap;

    if (pont1 != '.' || pont2 != '.') {
        throw std::invalid_argument("Hibas datum formatum!");
    }

    is >> ora >> kettospont >> perc;

    if (kettospont != ':') {

        throw std::invalid_argument("Hibas ido formatum!");
    }
    d.setEv(ev), d.setHonap(honap), d.setNap(nap), d.setOra(ora), d.setPerc(perc);

    return is;
}

Datum::Datum(const String& datumString) {
    // Először szóköz szerint spliteljük: "2024.05.09" és "12:30"
    String reszek[2];
    int db = 0;
    datumString.split(' ', reszek, db);

    String datumReszek[3];
    int datumDb = 0;
    reszek[0].split('.', datumReszek, datumDb);
    ev = datumReszek[0].int_konvert();
    honap =datumReszek[1].int_konvert();
    nap = datumReszek[2].int_konvert();

    String idoReszek[2];
    int idoDb = 0;
    reszek[1].split(':', idoReszek, idoDb);
    ora = idoReszek[0].int_konvert();
    perc = idoReszek[1].int_konvert();
}

Datum& Datum::operator=(const Datum& other) {
    if (this != &other) {  
        ev = other.ev;
        honap = other.honap;
        nap = other.nap;
        ora = other.ora;
        perc = other.perc;
    }
    return *this;
}

Datum::Datum(const Datum& other)
    : ev(other.ev),
    honap(other.honap),
    nap(other.nap),
    ora(other.ora),
    perc(other.perc) {
}