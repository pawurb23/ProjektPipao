#pragma once

#include <QList>
#include "BazaDanych.h"
#include "../model/OkresPrzygotowawczy.h"

class RepOkresow {
public:
    explicit RepOkresow(BazaDanych* baza);

    bool dodajOkres(const OkresPrzygotowawczy& okres) const;
    QList<OkresPrzygotowawczy> pobierzOkresy() const;
    bool usunOkres(int id) const;

private:
    BazaDanych* baza;
};