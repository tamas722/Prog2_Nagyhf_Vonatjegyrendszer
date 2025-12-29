#include <iostream>
#include "gtest_lite.h"
#include "fomenu.h"
#include "string5.h"
#include "memtrace.h" 
#include "vonat.h"
#include "datum.h"
#include "diakjegy.h"
#include "kocsi.h"
#include "jegy.hpp"
#include "ember.h"
#include "lista.hpp"
#include "normaljegy.h"
#include "nyugdijas.h"
#include "rokkantjegy.h"


int main()
{

    Fomenu menu;
    menu.start();



    TEST(Fomenu, VonatExportImport) {
        Vonat tesztVonat(
            String("CICA22"),
            String("Budapest"),
            String("Debrecen"),
            Datum(2025, 10, 10, 10, 10),
            Datum(2025, 10, 10, 12, 30),
            2,   // kocsik száma
            20   // helyek száma
        );

        // Vonat exportálása
        Lista<Vonat> exportVonatok;
        exportVonatok.beszur(tesztVonat);
        exportVonatok.exportal_fajlba("teszt_vonat.txt");

        // Importálása
        Lista<Vonat> importVonatok;
        Vonat::beolvas_fajlbol("teszt_vonat.txt", importVonatok);

        // Adatok egyezésének vizsgálata
        EXPECT_EQ(importVonatok.meret_lekerdez(), 1);
        EXPECT_EQ(importVonatok[0].getVonatszam(), String("CICA22"));
        EXPECT_EQ(importVonatok[0].getIndulasihely(), String("Budapest"));
        EXPECT_EQ(importVonatok[0].getErkezesihely(), String("Debrecen"));
        EXPECT_EQ(importVonatok[0].getIndulasi_ido(), Datum(2025, 10, 10, 10, 10));
        EXPECT_EQ(importVonatok[0].getErkezesi_ido(), Datum(2025, 10, 10, 12, 30));
        EXPECT_EQ(importVonatok[0].getKocsiszam(), 2);
        EXPECT_EQ(importVonatok[0].getHelyekszama(), 20);
    }END
   
      
        TEST(Fomenu, VonatKeresesVonatszamAlapjan) {
        Vonat tesztVonat(
            String("CICA23"),
            String("Keszthely"),
            String("Pecs"),
            Datum(2024, 5, 20, 10, 10),
            Datum(2024, 5, 20, 12, 10),
            2,   // kocsik száma
            20   // helyek száma
        );

     
        Lista<Vonat> vonatok;
        vonatok.beszur(tesztVonat);

        // kereses teszt
        Lista<Vonat> talalatok = vonatok.keres_mindet(Jegy::vonatszam_egyezik, String("CICA23"));

        // talatok ellenörzése
        EXPECT_TRUE(talalatok.meret_lekerdez() == 1);
        EXPECT_TRUE(talalatok[0].getVonatszam() == String("CICA23"));
        EXPECT_TRUE(talalatok[0].getIndulasihely() == String("Keszthely"));
        EXPECT_TRUE(talalatok[0].getErkezesihely() == String("Pecs"));
        EXPECT_TRUE(talalatok[0].getKocsiszam() == 2);
        EXPECT_TRUE(talalatok[0].getHelyekszama() == 20);
    }END

        
        TEST(Fomenu, VonatKeresesIndulasiHelyAlapjan) {
        Vonat tesztVonat(
            String("CICA24"),
            String("Budapest"),
            String("Debrecen"),
            Datum(2024, 6, 15, 8, 30),
            Datum(2024, 6, 15, 11, 45),
            3,   // kocsik száma
            25   // helyek száma
        );

      
        Lista<Vonat> vonatok;
        vonatok.beszur(tesztVonat);

        // kereses teszt
        Lista<Vonat> talalatok = vonatok.keres_mindet(Jegy::indulasihely_egyezik, String("Budapest"));

        // talatok ellenörzése
        EXPECT_TRUE(talalatok.meret_lekerdez() == 1);
        EXPECT_TRUE(talalatok[0].getVonatszam() == String("CICA24"));
        EXPECT_TRUE(talalatok[0].getIndulasihely() == String("Budapest"));
        EXPECT_TRUE(talalatok[0].getErkezesihely() == String("Debrecen"));
        EXPECT_TRUE(talalatok[0].getKocsiszam() == 3);
        EXPECT_TRUE(talalatok[0].getHelyekszama() == 25);
    }END

    TEST(Fomenu, VonatKeresesErkezesiHelyAlapjan) {
        Vonat tesztVonat(
            String("CICA25"),
            String("Szeged"),
            String("Miskolc"),
            Datum(2024, 7, 20, 14, 15),
            Datum(2024, 7, 20, 18, 30),
            4,   // kocsik száma
            30   // helyek száma
        );

 
        Lista<Vonat> vonatok;
        vonatok.beszur(tesztVonat);

        // kereses teszt
        Lista<Vonat> talalatok = vonatok.keres_mindet(Jegy::erkezesihely_egyezik, String("Miskolc"));

        // talatok ellenörzése
        EXPECT_TRUE(talalatok.meret_lekerdez() == 1);
        EXPECT_TRUE(talalatok[0].getVonatszam() == String("CICA25"));
        EXPECT_TRUE(talalatok[0].getIndulasihely() == String("Szeged"));
        EXPECT_TRUE(talalatok[0].getErkezesihely() == String("Miskolc"));
        EXPECT_TRUE(talalatok[0].getKocsiszam() == 4);
        EXPECT_TRUE(talalatok[0].getHelyekszama() == 30);
    }END

    TEST(Fomenu, VonatKeresesIndulasiIdoAlapjan) {
        Vonat tesztVonat(
            String("CICA26"),
            String("Győr"),
            String("Eger"),
            Datum(2024, 8, 10, 9, 45),
            Datum(2024, 8, 10, 13, 20),
            5,   // kocsik száma
            35   // helyek száma
        );

     
        Lista<Vonat> vonatok;
        vonatok.beszur(tesztVonat);

        // kereses teszt
        Datum keresettIdo(2024, 8, 10, 9, 45);
        Lista<Vonat> talalatok = vonatok.keres_mindet(Jegy::indulasi_ido_egyezik, keresettIdo);

        // talatok ellenörzése
        EXPECT_TRUE(talalatok.meret_lekerdez() == 1);
        EXPECT_TRUE(talalatok[0].getVonatszam() == String("CICA26"));
        EXPECT_TRUE(talalatok[0].getIndulasihely() == String("Győr"));
        EXPECT_TRUE(talalatok[0].getErkezesihely() == String("Eger"));
        EXPECT_TRUE(talalatok[0].getKocsiszam() == 5);
        EXPECT_TRUE(talalatok[0].getHelyekszama() == 35);
    }END

    TEST(Fomenu, VonatKeresesErkezesiIdoAlapjan) {
        Vonat tesztVonat(
            String("CICA27"),
            String("Pécs"),
            String("Szombathely"),
            Datum(2024, 9, 5, 16, 20),
            Datum(2024, 9, 5, 20, 15),
            6,   // kocsik száma
            40   // helyek száma
        );

        Lista<Vonat> vonatok;
        vonatok.beszur(tesztVonat);

        // kereses teszt
        Datum keresettIdo(2024, 9, 5, 20, 15);
        Lista<Vonat> talalatok = vonatok.keres_mindet(Jegy::erkezesi_ido_egyezik, keresettIdo);

        // talatok ellenörzése
        EXPECT_TRUE(talalatok.meret_lekerdez() == 1);
        EXPECT_TRUE(talalatok[0].getVonatszam() == String("CICA27"));
        EXPECT_TRUE(talalatok[0].getIndulasihely() == String("Pécs"));
        EXPECT_TRUE(talalatok[0].getErkezesihely() == String("Szombathely"));
        EXPECT_TRUE(talalatok[0].getKocsiszam() == 6);
        EXPECT_TRUE(talalatok[0].getHelyekszama() == 40);
    }END



    TEST(Vonat, Vonathozzaad) {
        String vonatszam = "ABC123";
        String indulasihely = "Budapest";
        String erkezesihely = "Debrecen";
        Datum indulasi_ido(2024, 5, 15, 10, 30);
        Datum erkezesi_ido(2024, 5, 15, 13, 45);
        int kocsiszam = 3;
        int helyekszama = 50;

        Vonat vonat(vonatszam, indulasihely, erkezesihely, indulasi_ido, erkezesi_ido, kocsiszam, helyekszama);

        EXPECT_EQ(vonatszam, vonat.getVonatszam());
        EXPECT_EQ(indulasihely, vonat.getIndulasihely());
        EXPECT_EQ(erkezesihely, vonat.getErkezesihely());
        EXPECT_EQ(indulasi_ido, vonat.getIndulasi_ido());
        EXPECT_EQ(erkezesi_ido, vonat.getErkezesi_ido());
        EXPECT_EQ(kocsiszam, vonat.getKocsiszam());
        EXPECT_EQ(helyekszama, vonat.getHelyekszama());
    } END


        

    TEST(Vonat, Vonatszamhoszteszt) {
        std::istringstream input(
            "ABC12\n"     // Túl rövid
            "ABCD123\n"   // Túl hosszú
            "!!!!\n"       //invalid karakter
            "ABCD12\n"      // Helyes vonatszám
            "Budapest\n"
            "Debrecen\n"
            "2024.5.15 10:30\n"
            "2024.5.15 13:45\n"
            "3\n"
            "50\n"
        );
        
        Vonat vonat;
        vonat.beolvas(input);
        
        EXPECT_EQ(String("ABCD12"), vonat.getVonatszam());
    } END

        

    TEST(Vonat, Egyenlovarosok) {
        std::istringstream input(
            "ABCD23\n"
            "Budapest\n"
            "Budapest\n"  // Hibás: ugyanaz a város
            "Budapest\n"
            "Debrecen\n"  // Helyes: különböző városok
            "2024.5.15 10:30\n"
            "2024.5.15 13:45\n"
            "3\n"
            "50\n"
        );
        
        Vonat vonat;
        vonat.beolvas(input);
        
        EXPECT_EQ(String("Budapest"), vonat.getIndulasihely());
        EXPECT_EQ(String("Debrecen"), vonat.getErkezesihely());
    } END

    TEST(Vonat, Hibasidopontok) {
        std::istringstream input(
            "ABCD24\n"
            "Budapest\n"
            "Debrecen\n"
            "2024.5.15 13:45\n"   // Későbbi idő
            "2024.5.15 10:30\n"   // Korábbi idő (hibás)
            "2024.5.15 10:30\n"   // Helyes indulási idő
            "2024.5.15 13:45\n"   // Helyes érkezési idő
            "3\n"
            "50\n"
        );
        
        Vonat vonat;
        vonat.beolvas(input);
        
        EXPECT_EQ(Datum(2024, 5, 15, 10, 30), vonat.getIndulasi_ido());
        EXPECT_EQ(Datum(2024, 5, 15, 13, 45), vonat.getErkezesi_ido());
    } END

    TEST(Vonat, Egyenloidopontok) {
        std::istringstream input(
            "ABCD25\n"
            "Budapest\n"
            "Debrecen\n"
            "2024.5.15 10:30\n"   // Indulási idő
            "2024.5.15 10:30\n"   // Ugyanaz az idő (hibás)
            "2024.5.15 10:30\n"   // Helyes indulási idő
            "2024.5.15 13:45\n"   // Helyes érkezési idő
            "3\n"
            "50\n"
        );
        
        Vonat vonat;
        vonat.beolvas(input);
        
        EXPECT_EQ(Datum(2024, 5, 15, 10, 30), vonat.getIndulasi_ido());
        EXPECT_EQ(Datum(2024, 5, 15, 13, 45), vonat.getErkezesi_ido());
    } END
    
        Lista<Vonat> vonatok; 

    // Tesztesetek:
    TEST(Jegy, NormalJegyFoglalas) {
        // Vonat létrehozás és beszúrás
        String vonatszam = "IC1234";
        String indulasihely = "Budapest";
        String erkezesihely = "Debrecen";
        Datum indulasi_ido(2024, 5, 9, 10, 30);
        Datum erkezesi_ido(2024, 5, 9, 13, 45);
        int kocsiszam = 3;
        int helyekszama = 50;

        Vonat vonat(vonatszam, indulasihely, erkezesihely, indulasi_ido, erkezesi_ido, kocsiszam, helyekszama);
        vonatok.beszur(vonat);

        // bemenet 
        std::istringstream input("IC1234\nNagy Janos\n30\nnem\n1\n25");
        std::streambuf* orig_cin = std::cin.rdbuf(input.rdbuf());

        // Jegy létrehozása
        Jegy* jegy = Jegy::beolvas(std::cin, vonatok);
        std::cin.rdbuf(orig_cin);

        // Kimenet ellenörzése
        std::stringstream output;
        jegy->kiir(output);
        std::string output_str = output.str();
        EXPECT_TRUE(output_str.find("Tipus: Normal jegy") != std::string::npos);
        delete jegy;
    } END

        TEST(Jegy, DiakJegyFoglalas) {
        // Teszt bemenet 
        std::istringstream input("IC1234\nKis Peter\n20\nnem\n1\n26");
        std::streambuf* orig_cin = std::cin.rdbuf(input.rdbuf());

        // Jegy létrehozása
        Jegy* jegy = Jegy::beolvas(std::cin, vonatok);
        std::cin.rdbuf(orig_cin);

        // Kimenet ellenőrzése
        std::stringstream output;
        jegy->kiir(output);
        std::string output_str = output.str();
        EXPECT_TRUE(output_str.find("Tipus: Diakjegy") != std::string::npos);
        delete jegy;
    } END

        TEST(Jegy, NyugdijasJegyFoglalas) {
        // Teszt bemenet 
        std::istringstream input("IC1234\nNagy Erzsebet\n70\nnem\n1\n27");
        std::streambuf* orig_cin = std::cin.rdbuf(input.rdbuf());

        // Jegy létrehozása
        Jegy* jegy = Jegy::beolvas(std::cin, vonatok);
        std::cin.rdbuf(orig_cin);

        // Kimenet ellenőrzése
        std::stringstream output;
        jegy->kiir(output);
        std::string output_str = output.str();
        EXPECT_TRUE(output_str.find("Tipus: Nyugdijasjegy") != std::string::npos);
        delete jegy;
    } END

        TEST(Jegy, RokkantJegyFoglalas) {
        // Teszt bemenet 
        std::istringstream input("IC1234\nKovacs Istvan\n40\nigen\n1\n28");
        std::streambuf* orig_cin = std::cin.rdbuf(input.rdbuf());

        // Jegy létrehozása
        Jegy* jegy = Jegy::beolvas(std::cin, vonatok);
        std::cin.rdbuf(orig_cin);

        // Kimenet ellenőrzése
        std::stringstream output;
        jegy->kiir(output);
        std::string output_str = output.str();
        EXPECT_TRUE(output_str.find("Tipus: Rokkant jegy") != std::string::npos);
        delete jegy;
    } END


        TEST(Jegy, HibasVonatszamKezeles) {
        // Teszt bemenet  - először hibás vonatszám, majd helyes
        std::istringstream input("IC9999\nIC1234\nNagy Janos\n30\nnem\n1\n29");
        std::streambuf* orig_cin = std::cin.rdbuf(input.rdbuf());

        // Jegy létrehozása
        Jegy* jegy = Jegy::beolvas(std::cin, vonatok);
        std::cin.rdbuf(orig_cin);

        // Kimenet ellenőrzése
        std::stringstream output;
        jegy->kiir(output);
        std::string output_str = output.str();

        // Ellenőrizzük, a helyességet
        EXPECT_TRUE(output_str.find("Vonatszam: IC123") != std::string::npos);
        EXPECT_TRUE(output_str.find("Tipus: Normal jegy") != std::string::npos);

        delete jegy;
    } END


        TEST(Jegy, Hibaskor) {
        // Teszt bemenet  - először hibás kor, majd helyes
        std::istringstream input("IC1234\nNagy Janos\n-1\n140\n55\nnem\n2\n10\n");
        std::streambuf* orig_cin = std::cin.rdbuf(input.rdbuf());

        
        Jegy* jegy = Jegy::beolvas(std::cin, vonatok);
        EXPECT_TRUE(jegy != nullptr);

        // Kimenet ellenőrzése
        std::stringstream output;
        jegy->kiir(output);
        std::string output_str = output.str();

        // Ellenőrizzük, a helyességet
        EXPECT_TRUE(output_str.find("Vonatszam: IC1234") != std::string::npos);
        EXPECT_TRUE(output_str.find("Tipus: Normal jegy") != std::string::npos);

        delete jegy;
        std::cin.rdbuf(orig_cin);
    } END
        

        TEST(Jegy, HibasRokkant) {
        // Teszt bemenet  - először hibás rokkant érték, majd helyes
        std::istringstream input("IC1234\nNagy Pista\n55\n9\nnem\n2\n11\n");
        std::streambuf* orig_cin = std::cin.rdbuf(input.rdbuf());

      
        Jegy* jegy = Jegy::beolvas(std::cin, vonatok);
        EXPECT_TRUE(jegy != nullptr);

        // Kimenet ellenőrzése
        std::stringstream output;
        jegy->kiir(output);
        std::string output_str = output.str();
        
        // Ellenőrizzük, a helyességet
        EXPECT_TRUE(output_str.find("Vonatszam: IC1234") != std::string::npos);
        EXPECT_TRUE(output_str.find("Tipus: Normal jegy") != std::string::npos);

        delete jegy;
        std::cin.rdbuf(orig_cin);
    } END


        TEST(Jegy, HibasHelyvalasztas) {
        std::istringstream input("IC1234\nNagy Karcsi\n55\nnem\n1\n100\n1\n25\n1\n3\n");
        std::streambuf* orig_cin = std::cin.rdbuf(input.rdbuf());

        Jegy* jegy = Jegy::beolvas(std::cin, vonatok);
        EXPECT_TRUE(jegy != nullptr);

        std::stringstream output;
        jegy->kiir(output);
        std::string output_str = output.str();

        EXPECT_TRUE(output_str.find("Vonatszam: IC1234") != std::string::npos);
        EXPECT_TRUE(output_str.find("Tipus: Normal jegy") != std::string::npos);
        EXPECT_TRUE(output_str.find("Helyszam: 3") != std::string::npos);

        delete jegy;
        std::cin.rdbuf(orig_cin);
    } END

        TEST(Fomenu, VonatokListazasa) {
        std::stringstream output;
        std::streambuf* orig_cout = std::cout.rdbuf(output.rdbuf());

        // Vonatok listázása
        vonatok.for_each(Vonat::cout_kiir);

        std::string output_str = output.str();

        // Ellenőrizzük, hogy a vonat szerepel a listában
        EXPECT_TRUE(output_str.find("Vonatszam: IC1234") != std::string::npos);
        EXPECT_TRUE(output_str.find("Indulas helye: Budapest") != std::string::npos);
        EXPECT_TRUE(output_str.find("Erkezes helye: Debrecen") != std::string::npos);
        EXPECT_TRUE(output_str.find("Indulas ideje: 2024.5.9 10:30") != std::string::npos); 
        EXPECT_TRUE(output_str.find("Erkezes ideje: 2024.5.9 13:45") != std::string::npos);
        EXPECT_TRUE(output_str.find("Kocsik szama: 3") != std::string::npos);
        EXPECT_TRUE(output_str.find("Helyek szama:50") != std::string::npos); 

        std::cout.rdbuf(orig_cout);
    } END
  
        TEST(Fomenu, JegyekListazasa) {
        Vonat vonat(
            String("I11234"),
            String("Janoshaza"),
            String("Sümeg"),
            Datum(2025, 10, 10, 10, 10),
            Datum(2025, 10, 10, 10, 55),
            2,   // kocsik száma
            20   // helyek száma
        );
        vonatok.beszur(vonat);

        Ember ember("Varga Tamas", 20, "nem");

        Jegy* jegy = new Diakjegy(
            String("I11234"),
            String("Janoshaza"),
            String("Sümeg"),
            Datum(2025, 10, 10, 10, 10),
            Datum(2025, 10, 10, 10, 55),
            1,  // kocsi szám
            10, // hely szám
            ember
        );

        HeterogenLista<Jegy> jegyek;
        jegyek.beszur(jegy);

        std::ostringstream output;
        std::streambuf* orig_cout = std::cout.rdbuf(output.rdbuf());

        jegyek.for_each([](Jegy* j) { j->kiir(std::cout); });

        std::cout.rdbuf(orig_cout);
        std::string result = output.str();

        EXPECT_TRUE(result.find("Vonatszam: I11234") != std::string::npos);
        EXPECT_TRUE(result.find("Indulasi hely: Janoshaza") != std::string::npos);
        EXPECT_TRUE(result.find("Erkezesi hely: Sümeg") != std::string::npos);
        EXPECT_TRUE(result.find("Indulasi ido: 2025.10.10 10:10") != std::string::npos);
        EXPECT_TRUE(result.find("Erkezesi ido: 2025.10.10 10:55") != std::string::npos);
        EXPECT_TRUE(result.find("Kocsi: 1") != std::string::npos);
        EXPECT_TRUE(result.find("Helyszam: 10") != std::string::npos);
        EXPECT_TRUE(result.find("Utas neve: Varga Tamas") != std::string::npos);
        EXPECT_TRUE(result.find("Tipus: Diakjegy") != std::string::npos);
        EXPECT_TRUE(result.find("Az ar: 450 FT") != std::string::npos);
    }
    END



    return 0;
}
