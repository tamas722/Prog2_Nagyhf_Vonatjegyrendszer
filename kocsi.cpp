#include <iomanip> 
#include "kocsi.h"
#include "vonat.h"

Kocsi::Kocsi(int kocsikszama, int helyekszama): kocsikszama(kocsikszama), helyekszama(helyekszama),meret(helyekszama),szabad_helyek_szama(meret), foglalt_helyek() 
{}

Kocsi::Kocsi(const Kocsi& other) : kocsikszama(other.kocsikszama), helyekszama(other.helyekszama), meret(other.meret),
szabad_helyek_szama(other.szabad_helyek_szama), foglalt_helyek(other.foglalt_helyek) {}

Kocsi& Kocsi::operator=(const Kocsi& other) {
	if (this != &other) {
		kocsikszama = other.kocsikszama;
		helyekszama = other.helyekszama;
		meret = other.meret;
		szabad_helyek_szama = other.szabad_helyek_szama;
		foglalt_helyek = other.foglalt_helyek;
	}
	return *this;
}

void Kocsi::foglal_hely(int helyIndex) {
	if (helyIndex < 1 || helyIndex > helyekszama) {
		throw std::out_of_range("Ervenytelen hely index!");
	}

	if (foglaltE(helyIndex)) {
		throw std::runtime_error("A hely mar foglalt!");
	}

	foglalt_helyek.beszur(helyIndex);
	szabad_helyek_szama--;
	std::cout << std::endl;
	std::cout << "Sikeres foglalas: " << kocsikszama << ". kocsi " << helyIndex << ". hely" << std::endl;
}


bool Kocsi::foglaltE(int helyIndex) const {
	if (helyIndex < 1 || helyIndex > helyekszama) {
		throw std::out_of_range("Ervenytelen helyszam!");
	}

	for (size_t i = 0; i < foglalt_helyek.meret_lekerdez(); i++) {
		if (foglalt_helyek[i] == helyIndex) {
			return true;
		}
	}
	return false;
}

void Kocsi::helytomb_kiir() const {
	std::cout << "Kocsi #" << kocsikszama << " helyek allapota:" << std::endl;
	std::cout << "Helyszamok: ";
	for (int i = 1; i <= helyekszama; i++) {
		std::cout << std::setw(3) << i << " ";
	}
	std::cout << std::endl;

	std::cout << "Foglaltsag: ";
	for (int i = 1; i <= helyekszama; i++) {
		if (foglaltE(i)) {
			std::cout << std::setw(3) << "X" << " ";
		}
		else {
			std::cout << std::setw(3) << "O" << " ";
		}
	}
	std::cout << std::endl << std::endl;
}
