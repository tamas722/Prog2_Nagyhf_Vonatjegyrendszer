#ifndef NORMALJEGY_H
#define NORMALJEGY_H
#include "memtrace.h"
#include "jegy.hpp"

class NormalJegy: public Jegy{
public:
    using Jegy::Jegy;
    /**
     * @brief Visszaadja egy normál jegy árat.
     *
     * @return A normál ár egész számként.
     */
    double kiszamolAr() const override;
    void kiir(std::ostream& os) const override;

};

#endif