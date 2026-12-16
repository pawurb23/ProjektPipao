#pragma once

#include <QDate>
#include <QList>
#include "BazaDanych.h"
#include "../model/Plywanie.h"

class RepPlywanie {
public:
    explicit RepPlywanie(BazaDanych* baza);

    QList<StylPlywacki> pobierzStyle() const;

    bool dodajTrening(const TreningPlywacki& trening) const;
    QList<TreningPlywacki> pobierzTreningi(const QDate& od = QDate(), const QDate& doDaty = QDate()) const;
    bool usunTrening(int id) const;

    bool dodajZawody(const Zawody& zawody) const;
    QList<Zawody> pobierzZawody(const QDate& od = QDate(), const QDate& doDaty = QDate()) const;
    bool usunZawody(int id) const;

private:
    QList<InterwalPlywacki> pobierzInterwalyTreningu(int treningId) const;
    QList<WynikZawodow> pobierzWynikiZawodow(int zawodyId) const;
    BazaDanych* baza;
};