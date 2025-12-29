#ifndef DIAKJEGY_H
#define DIAKJEGY_H
#include "memtrace.h"
#include "jegy.hpp"


class Diakjegy : public Jegy {
public:
    using Jegy::Jegy;
    /**
     * @brief Visszaadja egy diak számára érvényes árat.
     *
     * @return A kedvezményes ár egész számként.
     */
    double kiszamolAr() const override;
    void kiir(std::ostream& os) const override;

};

#endif