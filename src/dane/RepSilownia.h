#pragma once

#include <QDate>
#include <QList>
#include "BazaDanych.h"
#include "../model/Silownia.h"

class RepSilownia {
public:
    explicit RepSilownia(BazaDanych* baza);

    bool dodajCwiczenie(const Cwiczenie& cwiczenie) const;
    QList<Cwiczenie> pobierzCwiczenia() const;

    bool dodajTrening(const TreningSilowy& trening) const;
    QList<TreningSilowy> pobierzTreningi(const QDate& od = QDate(), const QDate& doDaty = QDate()) const;
    bool usunTrening(int id) const;

private:
    QList<WpisSilowy> pobierzWpisyTreningu(int treningId) const;
    BazaDanych* baza;
};