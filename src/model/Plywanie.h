#pragma once

#include <QDate>
#include <QList>
#include <QString>

struct StylPlywacki {
    int id = 0;
    QString nazwa;
};

struct InterwalPlywacki {
    int id = 0;
    int treningId = 0;
    int stylId = 0;
    int powtorzenia = 0;
    int dystansOdcinkaM = 0;
    double czasOdcinkaSek = 0.0;
    int przerwaSek = 0;
    QString opis;

    int obliczDystansZadania() const { return powtorzenia * dystansOdcinkaM; }
};

struct TreningPlywacki {
    int id = 0;
    QDate data;
    int dlugoscBasenuM = 25;
    int dystansCalkowityM = 0;
    QString notatki;
    QList<InterwalPlywacki> interwaly;
};

struct WynikZawodow {
    int id = 0;
    int zawodyId = 0;
    int stylId = 0;
    int dystansM = 0;
    double czasSek = 0.0;
};

struct Zawody {
    int id = 0;
    QString nazwa;
    QString typStartu = "zawody";
    QDate data;
    int dlugoscBasenuM = 25;
    QList<WynikZawodow> wyniki;
};