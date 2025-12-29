#include "fomenu.h"
#include "diakjegy.h"
#include "nyugdijas.h"
#include "rokkantjegy.h"
#include "normaljegy.h"
#include "lista.hpp"

void Fomenu::start()
{
    Lista<Vonat> vonatok;
    HeterogenLista<Jegy> jegyek;
    int valasztas;

    do {
        menupontok();
        std::cout << "Kerem a valasztot szamot: ";
        std::cin >> valasztas;

        switch(valasztas) {
        case 1: {
            Vonat ujvonat;
            ujvonat.beolvas(std::cin);
            vonatok.beszur(ujvonat);
            break;
        }
        case 2:
        {
            vonatok.for_each(Vonat::cout_kiir);
        }break;
        case 3:
        {
            try {
                Jegy* jegy = Jegy::beolvas(std::cin, vonatok);
                if (jegy != nullptr) {
                    jegyek.beszur(jegy);
                }
            } catch (const std::exception& e) {
                std::cerr << "Hiba törtent:"<<e.what() << std::endl;
            }
        }break;
        case 4:
        {
            jegyek.for_each(Jegy::cout_ptr_kiir);
        }break;
        case 5:{
            std::string fajlnev;
            std::cout << "Adja meg a fajl nevet: ";
            std::cin >> fajlnev;
            Vonat::beolvas_fajlbol(fajlnev.c_str(), vonatok);
        }break;
        case 6:
        {
            vonatok.exportal_fajlba("vonat_export.txt");
        } 
        break;
        case 7:
        {
            vonatKereses(vonatok);
        }break;
        case 0: {
            std::cout << "Kilepve !" << std::endl;
            break;
        }
        default:
            std::cout << "Ervenytelen valasztas!"<<std::endl; break;
        }
    } while (valasztas != 0);
}


void Fomenu::vonatKereses(const Lista<Vonat>& vonatok) {
    int valasztas;

    std::cout << "Keresesi feltetelek:"<<std::endl;
    std::cout << "1 - Vonatszam alapjan"<<std::endl;
    std::cout << "2 - Indulasi hely alapjan"<<std::endl;
    std::cout << "3 - Erkezesi hely alapjan"<<std::endl;
    std::cout << "4 - Indulasi ido alapjan"<<std::endl;
    std::cout << "5 - Erkezesi ido alapjan"<<std::endl;
    std::cout << "Valasztas: ";
    std::cin >> valasztas;

    switch (valasztas) {
    case 1: {
        String keresett_vonatszam;
        std::cout << "Adja meg a keresett erteket: ";
        std::cin >> keresett_vonatszam;

        Lista<Vonat> talalatok = vonatok.keres_mindet(Jegy::vonatszam_egyezik, keresett_vonatszam);

        if (talalatok.meret_lekerdez() == 0) {
            std::cout << "Nem talalhato vonat!" << std::endl;
        }
        else {
            std::cout << "Talalatok:" << std::endl;
            for (size_t i = 0; i < talalatok.meret_lekerdez(); i++) {
                talalatok[i].kiir(std::cout);
            }
        }
        break;
    }
    case 2: {
        String keresett_indulasihely;
        std::cout << "Adja meg a keresett erteket: ";
        std::cin >> keresett_indulasihely;

        Lista<Vonat> talalatok = vonatok.keres_mindet(Jegy::indulasihely_egyezik, keresett_indulasihely);

        if (talalatok.meret_lekerdez() == 0) {
            std::cout << "Nem talalhato vonat!" << std::endl;
        }
        else {
            std::cout << "Talalatok:" << std::endl;
            for (size_t i = 0; i < talalatok.meret_lekerdez(); i++) {
                talalatok[i].kiir(std::cout);
            }
        }
        break;
    }
    case 3: {
        String keresett_erkezesihely;
        std::cout << "Adja meg a keresett erteket: ";
        std::cin >> keresett_erkezesihely;

        Lista<Vonat> talalatok = vonatok.keres_mindet(Jegy::erkezesihely_egyezik, keresett_erkezesihely);

        if (talalatok.meret_lekerdez() == 0) {
            std::cout << "Nem talalhato vonat!" << std::endl;
        }
        else {
            std::cout << "Talalatok:" << std::endl;
            for (size_t i = 0; i < talalatok.meret_lekerdez(); i++) {
                talalatok[i].kiir(std::cout);
            }
        }
        break;
    }
    case 4: {
        Datum keresett_indulasiido;
        std::cout << "Adja meg a keresett erteket: ";
        std::cin >> keresett_indulasiido;

        Lista<Vonat> talalatok = vonatok.keres_mindet(Jegy::indulasi_ido_egyezik, keresett_indulasiido);

        if (talalatok.meret_lekerdez() == 0) {
            std::cout << "Nem talalhato vonat!" << std::endl;
        }
        else {
            std::cout << "Talalatok:" << std::endl;
            for (size_t i = 0; i < talalatok.meret_lekerdez(); i++) {
                talalatok[i].kiir(std::cout);
            }
        }
        break;
    }
    case 5: {
        Datum keresett_erkezesiido;
        std::cout << "Adja meg a keresett erteket: ";
        std::cin >> keresett_erkezesiido;

        Lista<Vonat> talalatok = vonatok.keres_mindet(Jegy::erkezesi_ido_egyezik, keresett_erkezesiido);

        if (talalatok.meret_lekerdez() == 0) {
            std::cout << "Nem talalhato vonat!" << std::endl;
        }
        else {
            std::cout << "Talalatok:" << std::endl;
            for (size_t i = 0; i < talalatok.meret_lekerdez(); i++) {
                talalatok[i].kiir(std::cout);
            }
        }
        break;
    }
    default:
        std::cout << "Ervenytelen valasztas!"<<std::endl;
        return;
    }

}
void Fomenu::menupontok()
{
    std::cout << "1 - Vonathozzaadas" << std::endl;
    std::cout << "2 - Vonatok listazasa" << std::endl;
    std::cout << "3 - Jegyfoglalas" << std::endl;
    std::cout << "4 - Jegyek listazasa" << std::endl;
    std::cout << "5 - Vonatok importalas" << std::endl;
    std::cout << "6 - Vonatok exportalasa fajlba" << std::endl;
    std::cout << "7 - Vonat keresese" << std::endl;
    std::cout << "0 - Kilepes" << std::endl;
}