#ifndef STRING_H
#define STRING_H

#include <iostream>
#include "memtrace.h"

class String {
    char* pData;        ///< pointer az adatra
    size_t len;         ///< hossz lezáró nulla nélkül
    friend String operator+(const char c, const String& s);
public:
    /// Kiírunk egy Stringet (debug célokra)
    /// Ezt a tagfüggvényt elkészítettük, hogy használja a hibák felderítéséhez.
    /// Igény szerint módosítható
    /// @param txt - nullával lezárt szövegre mutató pointer.
    ///              Ezt a szöveget írjuk ki a debug információ előtt.
    void printDbg(const char* txt = "") const {
        std::cout << txt << "[" << len << "], "
            << (pData ? pData : "(NULL)") << '|' << std::endl;
    }


        /// Paraméter nélküli konstruktor:
    String() :len(0) {
        pData = new char[1];
        pData[0] = '\0';
    }

    /// Sztring hosszát adja vissza.
    /// @return sztring tényleges hossza (lezáró nulla nélkül).
    size_t size() const { return len; }

    /// C-sztringet ad vissza
    /// @return pointer a tárolt, vagy azzal azonos tartalmú nullával lezárt sztring-re.
    const char* c_str() const { return pData; }


    String(char);
    String(const char*);
    String(const String&);
    String& operator=(const String&);
    String operator+(const char&) const;
    String operator+(const String&) const;
    bool operator==(const String&) const;
    bool operator!=(const String&) const;
    char& operator[](size_t);
    const char& operator[](size_t) const;
    String kisbetusit() const;
    void split( char elvalaszto, String* eredmenyek, int& eredmenyek_szama) const;
    int int_konvert() const;
    String& operator+=(char karakter);
    ~String()
    {

        delete[] pData;
    }



}; 



std::ostream& operator<<(std::ostream& os, const String& s);
std::istream& operator>>(std::istream& is, String& s);




#endif
