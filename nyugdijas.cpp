#include "nyugdijas.h"


double Nyugdijas::kiszamolAr() const
{
    int indulas = getindulasora() * 60 + getindulasperc();
    int erkezes = geterkezesora() * 60 + geterkezesperc();
    double jegyar = 0;
    int menetido = erkezes - indulas;
    if (menetido <= 0) // ez azért mert pl ha az indulas 23:20-kor van és az érkezés pedig pl 00:30
    {
        menetido += 24 * 60;
    }

    String kicsi = getrokkant().kisbetusit();
    if (kicsi != "igen" && getkor() >65)
    {
        jegyar = 0;
    }

    return jegyar;
}


void Nyugdijas::kiir(std::ostream& os) const
{
    Jegy::kiir(os);
    os << "Tipus: Nyugdijasjegy\n";
    std::cout << "Az ar: " << kiszamolAr() << " FT" << std::endl;
}