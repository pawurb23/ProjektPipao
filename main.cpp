#include <QApplication>
#include <QDebug>
#include "src/dane/BazaDanych.h"
#include "src/dane/RepPlywanie.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    BazaDanych baza;
    if (!baza.polacz("dziennik_plywaka.db") || !baza.inicjalizujTabele()) {
        return 1;
    }

    RepPlywanie repoPlywania(&baza);

    const auto style = repoPlywania.pobierzStyle();
    int klasycznyId = 0;
    for (const auto& s : style) {
        if (s.nazwa == "klasyczny") {
            klasycznyId = s.id;
        }
    }

    // 1. Test treningu z interwalem
    if (repoPlywania.pobierzTreningi().isEmpty() && klasycznyId > 0) {
        TreningPlywacki t;
        t.data = QDate(2026, 10, 14);
        t.dlugoscBasenuM = 25;
        t.dystansCalkowityM = 3500;
        t.notatki = "-";
        t.interwaly.append({ 0, 0, klasycznyId, 8, 100, 78.5, 20, "Zadanie glowne" });
        repoPlywania.dodajTrening(t);
    }

    // 2. Test zawodow z dwoma startami
    if (repoPlywania.pobierzZawody().isEmpty() && klasycznyId > 0) {
        Zawody z;
        z.nazwa = "ZMP";
        z.typStartu = "zawody";
        z.data = QDate(2026, 10, 25);
        z.dlugoscBasenuM = 25;
        z.wyniki.append({ 0, 0, klasycznyId, 50, 30.85 });
        z.wyniki.append({ 0, 0, klasycznyId, 100, 67.40 });
        repoPlywania.dodajZawody(z);
    }

    for (const auto& t : repoPlywania.pobierzTreningi()) {
        qDebug() << "Trening:" << t.data.toString(Qt::ISODate)
                 << t.dystansCalkowityM << "m | interwalow:" << t.interwaly.size();
    }

    for (const auto& z : repoPlywania.pobierzZawody()) {
        qDebug() << "Zawody:" << z.nazwa << z.data.toString(Qt::ISODate)
                 << "| startow:" << z.wyniki.size();
        for (const auto& w : z.wyniki) {
            qDebug() << "  dystans:" << w.dystansM << "m | czas:" << w.czasSek << "s";
        }
    }

    return 0;
}