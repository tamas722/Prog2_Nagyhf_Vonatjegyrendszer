#ifndef NYUGDIJAS_H
#define NYUGDIJAS_H
#include "memtrace.h"
#include "jegy.hpp"


class Nyugdijas : public Jegy {
public:
    using Jegy::Jegy;
    /**
     * @brief Visszaadja egy nyugdíjas számára érvényes árat.
     *
     * @return A kedvezményes ár egész számként.
     */
    double kiszamolAr() const override;
    void kiir(std::ostream& os) const override;

};

#endif