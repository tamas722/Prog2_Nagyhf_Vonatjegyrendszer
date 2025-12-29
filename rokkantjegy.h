#ifndef ROKKANTJEGY_H
#define ROKKANTJEGY_H
#include "memtrace.h"
#include "jegy.hpp"

class Rokkantjegy: public Jegy{
public:
    using Jegy::Jegy;
    /**
    * @brief Visszaadja egy rokkant számára érvényes árat.
    *
    * @return A kedvezményes ár egész számként.
    */
    double kiszamolAr() const override;
    void kiir(std::ostream& os) const override;

};

#endif

