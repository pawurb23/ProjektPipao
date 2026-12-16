#pragma once

#include <QDate>
#include <QList>
#include <QString>

struct Cwiczenie {
    int id = 0;
    QString nazwa;
    QString kategoria;
};

struct WpisSilowy {
    int id = 0;
    int treningId = 0;
    int cwiczenieId = 0;
    int serie = 0;
    int powtorzenia = 0;
    double ciezarKg = 0.0;

    double obliczObjetosc() const { return serie * powtorzenia * ciezarKg; }

    double szacuj1RM() const {
        if (ciezarKg <= 0.0 || powtorzenia <= 0) { return 0.0; }
        else if (powtorzenia == 1) { return ciezarKg; }
        else { return ciezarKg * (1.0 + powtorzenia / 30.0); }
    }
};

struct TreningSilowy {
    int id = 0;
    QDate data;
    QString notatki;
    QList<WpisSilowy> wpisy;

    double obliczLacznaObjetosc() const {
        double suma = 0.0;
        for (const auto& wpis : wpisy) { suma += wpis.obliczObjetosc(); }
        return suma;
    }
};
