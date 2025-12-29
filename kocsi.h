#ifndef KOCSI_H
#define KOCSI_H
#include "memtrace.h"
#include "lista.hpp"

class Kocsi {
private:
    int kocsikszama;
    int helyekszama;
    size_t meret;
    size_t szabad_helyek_szama;
    Lista<int> foglalt_helyek;

public:
    
    Kocsi(int kocsikszama = 0, int helyekszama = 0);

    /**
     * @brief Egy adott hely lefoglalása a kocsiban.
     *
     * @param helyIndex A lefoglalandó hely indexe (1-től kezdődően).
     * @throw std::out_of_range ha a hely indexe érvénytelen
     * @throw std::runtime_error ha a hely már foglalt
     */
    void foglal_hely(int helyIndex);

    /**
     * @brief Megvizsgálja, hogy egy adott hely foglalt-e.
     *
     * @param helyIndex A hely indexe, amelynek a foglaltságát vizsgáljuk.
     * @return Igaz, ha a hely foglalt, egyébként hamis.
     * @throw std::out_of_range ha a hely indexe érvénytelen
     */
    bool foglaltE(int helyIndex) const;

    /**
     * @brief Kiírja a kocsi helyeinek állapotát.
     */
    void helytomb_kiir() const;

    Kocsi(const Kocsi& other);
    Kocsi& operator=(const Kocsi& other);
};

#endif
