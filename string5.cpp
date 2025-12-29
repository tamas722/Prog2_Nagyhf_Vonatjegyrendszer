/**
 *
 * \file string5.cpp
 *
 * Itt kell megvalósítania a hiányzó tagfüggvényeket.
 * Segítségül megadtuk a C++ nem OO eszközeinek felhasználásával készített String-kezelő
 * függvényke neveit.
 *
 * Ha valamit INLINE-ként valósít meg, akkor annak a string5.h-ba kell kerülnie,
 * akár kívül akár osztályon belül definiálja. (Az inline függvényeknek minden
 * fordítási egységben elérhetőknek kell lenniük)
 * *
 * A teszteléskor ne felejtse el beállítani a string5.h állományban az ELKESZULT makrót.
 *
 */

#ifdef _MSC_VER
 // MSC ne adjon figyelmeztető üzenetet a C sztringkezelő függvényeire
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <iostream>            
#include <cstring>             

#include "memtrace.h"          
#include "string5.h"
#include<cctype>


String::String(char karakter)
{
    len = 1;
    pData = new char[len + 1];
    pData[0] = karakter;
    pData[1] = '\0';
}

String::String(const char* str)
{
    len = strlen(str);
    pData = new char[len + 1];
    strcpy(pData, str);
    pData[len] = '\0';
}

String::String(const String& str) : pData(str.pData), len(str.len)
{
    pData = new char[len + 1];
    for (size_t i = 0;i < len;i++)
    {
        pData[i] = str.pData[i];
    }

    pData[len] = '\0';
}

String& String::operator=(const String& rhs_s) {
    if (this != &rhs_s) {  
        delete[] pData;  
        len = rhs_s.len;  
        pData = new char[len + 1];  
        strcpy(pData, rhs_s.pData);  
    }
    return *this;
}


String String::operator+(const char& c) const
{
    String uj;
    uj.len = len + 1;
    delete[] uj.pData;
    uj.pData = new char[uj.size() + 1];
    strcpy(uj.pData, pData);
    uj.pData[len] = c;
    uj.pData[len + 1] = '\0';

    return uj;
}

String String::operator+(const String& s) const {
    String uj;
    uj.len = len + s.size();
    delete[] uj.pData;
    uj.pData = new char[uj.size() + 1];
    strcpy(uj.pData, pData);
    strcat(uj.pData, s.c_str());
    return uj;
}

String operator+(const char c, const String& s) {
    String uj;
    uj.len = s.size() + 1;
    delete[] uj.pData;
    uj.pData = new char[uj.size() + 1];
    uj.pData[0] = c;
    strcpy(uj.pData + 1, s.c_str());
    return uj;
}

char& String::operator[](size_t i) {
    if (i >= len)
        throw "CYNXF8";
    return pData[i];
}

const char& String::operator[](size_t i) const {
    if (i >= len)
        throw "CYNXF8";
    return pData[i];
}

std::ostream& operator<<(std::ostream& os, const String& s) {
    os << s.c_str();
    return os;
}

bool String::operator==(const String& masik) const
{
    if (this->len != masik.len) return false;
    return strcmp(this->pData, masik.pData) == 0;
}


std::istream& operator>>(std::istream& is, String& s0) {
    unsigned char ch;
    s0 = String("");            
    std::ios_base::fmtflags fl = is.flags(); 
    is.setf(std::ios_base::skipws);			
    while (is >> ch) {
        is.unsetf(std::ios_base::skipws);	
        if (isspace(ch)) {
            is.putback(ch);             
            break;
        }
        else {
            s0 = s0 + ch;            
        }
    }
    is.setf(fl);						
    return is;
}


String String::kisbetusit() const {
    String kisbetus;
    for (size_t i = 0; i < this->size(); ++i) {
        char karakter =static_cast<char>(std::tolower(this->pData[i]));
        kisbetus = kisbetus + karakter;
    }
    return kisbetus;
}

bool String::operator!=(const String& rhs) const
{
    return !(*this == rhs);
}

void String::split(char elvalaszto, String* eredmenyek, int& eredmenyek_szama) const {
    size_t kezdo = 0;
    eredmenyek_szama = 0;

    for (size_t i = 0; i <= this->size(); ++i) {
        if (i == this->size() || (*this)[i] == elvalaszto) {        
            String ideiglenes;                              
            for (size_t j = kezdo; j < i; ++j) {
                ideiglenes = ideiglenes + (*this)[j];
            }
            eredmenyek[eredmenyek_szama++] = ideiglenes;
            kezdo = i + 1;
        }
    }
}



int String::int_konvert() const {
    int szam = 0;
    const char* str = c_str();  

    for (size_t i = 0; str[i] != '\0'; ++i) {       
        if (str[i] < '0' || str[i] > '9') {
            throw std::invalid_argument("Nem ervenyes pozitiv egesz szam!");  
        }
        szam = szam * 10 + (str[i] - '0');
    }

    return szam;
}

String& String::operator+=(char karakter) {
    char* ujData = new char[len + 2];  

    for (size_t i = 0; i < len; ++i) {
        ujData[i] = pData[i];
    }
    ujData[len] = karakter;

    ujData[len + 1] = '\0';

    delete[] pData;
    pData = ujData;
    ++len; 

    return *this; 
}

