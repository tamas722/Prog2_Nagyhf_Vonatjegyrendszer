#include "ember.h"
#include "string5.h"
#include <iostream>

Ember::Ember()
{
    nev = "Kis Bela";
    kor = 30;
    rokkant = "nem";
}

Ember::Ember(String nev, int kor, String rokkant):nev(nev), kor(kor),rokkant(rokkant){}

void Ember::nevValid(const String& nev)
{
    for (size_t i = 0; i < nev.size(); i++) {
        char karakter = nev[i];
        if (!((karakter >= 'A' && karakter <= 'Z') || (karakter >= 'a' && karakter <= 'z') || (karakter ==' ') || (karakter=='-'))) {
            throw std::invalid_argument("Nem megfelelo nev ertek,csak kis/nagy betuket szokozt es kotojelet tartalmazhat!");
        }
    }
}

void Ember::korValid(int kor) {
    if (kor <= 0 || kor > 120) {
        throw std::invalid_argument("Nem megfelelo kor ertek, a kor 0 - 120 kozott legyen!");
    }
}

void Ember::rokkantValid(const String& rokkant) {
    String kicsi = rokkant.kisbetusit();
    if (kicsi != "igen" && kicsi != "nem") {
        throw std::invalid_argument("Nem megfelelo ertek!");
    }
}

String Ember::getNev() const {
    return nev;
}

int Ember::getKor() const{
    return kor;
}

String Ember::getRokkant() const {
    return rokkant;
}

void Ember::beolvas_nev(std::istream& is)
{
    bool nev_helyes = true;
    do {
        try {
            nev_helyes = true;
            char karakter;
            std::cout << "Nev: ";
            nev = "";
            while (is.get(karakter)) {
                if (karakter == '\n' || karakter == '\0') {
                    break;  
                }
                nev += karakter;  
            }
            nevValid(nev);
        } catch (const std::invalid_argument& e) {
            nev_helyes = false;
            std::cout <<"Hiba:"<<e.what() << std::endl;
            is.clear();
        }
    } while (!nev_helyes);
   
    bool kor_valid = true;
    do {
        try {
            kor_valid = true;
            std::cout << "Kor: ";
            is >> kor;
            korValid(kor);
        } catch (const std::invalid_argument& e) {
            kor_valid = false;
            std::cout << "Hiba:"<<e.what() << std::endl;
            is.clear();
        }
    } while (!kor_valid);

    bool helyes_rokkant = true;
    do {
        try {
            helyes_rokkant = true;
            std::cout << "Rokkant: ";
            is >> rokkant;
            rokkantValid(rokkant);
            break;
        } catch (const std::invalid_argument& e) {
            helyes_rokkant = false;
            std::cout <<"Hiba:"<< e.what() << std::endl;
            is.clear();
        }
    } while (!helyes_rokkant);
}

std::ostream& operator<<(std::ostream& os, const Ember& ember)
{
    os << ember.getNev();
    return os;
}

Ember::Ember(const Ember& other)
    : nev(other.nev),        
    kor(other.kor),        
    rokkant(other.rokkant) 
{
    
}


Ember& Ember::operator=(const Ember& other) {
    if (this != &other) {  
        nev = other.nev;      
        kor = other.kor;      
        rokkant = other.rokkant; 
    }
    return *this;  
}