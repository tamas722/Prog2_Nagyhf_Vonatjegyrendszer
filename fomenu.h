#ifndef FOMENU_H
#define FOMENU_H


#include <iostream>
#include "memtrace.h"
#include "string5.h"
#include "lista.hpp"
#include "vonat.h"
#include "ember.h"
#include "jegy.hpp"
#include "datum.h"

class Fomenu {
public:
    void start();
    void menupontok();
    void vonatKereses(const Lista<Vonat>& vonatok);
};

#endif
