#pragma once

#include <QDate>
#include <QList>

struct PunktWykresu {
    QDate data;
    double wartosc = 0.0;
};

struct WynikKorelacji {
    bool maWystarczajacoDanych = false;
    double wspolczynnikPearsona = 0.0;
    int liczbaPar = 0;
    QList<PunktWykresu> seriaSily;
    QList<PunktWykresu> seriaZawodow;
};
