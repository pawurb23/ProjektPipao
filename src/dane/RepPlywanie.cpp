#include "RepPlywanie.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

RepPlywanie::RepPlywanie(BazaDanych* baza)
    : baza(baza) {}

QList<StylPlywacki> RepPlywanie::pobierzStyle() const {
    QList<StylPlywacki> lista;
    QSqlQuery query(baza->pobierzPolaczenie());

    if (!query.exec("SELECT id, nazwa FROM STYLE_PLYWACKIE ORDER BY id ASC;")) {
        qWarning() << "Blad pobierania stylow:" << query.lastError().text();
        return lista;
    }

    while (query.next()) {
        StylPlywacki styl;
        styl.id = query.value("id").toInt();
        styl.nazwa = query.value("nazwa").toString();
        lista.append(styl);
    }

    return lista;
}

bool RepPlywanie::dodajTrening(const TreningPlywacki& trening) const {
    QSqlDatabase db = baza->pobierzPolaczenie();

    if (!db.transaction()) {
        qWarning() << "Nie udalo sie rozpoczac transakcji:" << db.lastError().text();
        return false;
    }

    QSqlQuery queryTrening(db);
    queryTrening.prepare(R"(
        INSERT INTO TRENINGI_PLYWACKIE (data, dlugosc_basenu_m, dystans_calkowity_m, notatki)
        VALUES (:data, :dlugosc_basenu_m, :dystans_calkowity_m, :notatki);
    )");
    queryTrening.bindValue(":data", trening.data.toString(Qt::ISODate));
    queryTrening.bindValue(":dlugosc_basenu_m", trening.dlugoscBasenuM);
    queryTrening.bindValue(":dystans_calkowity_m", trening.dystansCalkowityM);
    queryTrening.bindValue(":notatki", trening.notatki);

    if (!queryTrening.exec()) {
        qWarning() << "Blad dodawania treningu plywackiego:" << queryTrening.lastError().text();
        db.rollback();
        return false;
    }

    const int noweTreningId = queryTrening.lastInsertId().toInt();

    QSqlQuery queryInterwal(db);
    queryInterwal.prepare(R"(
        INSERT INTO INTERWALY_PLYWACKIE
            (trening_id, styl_id, powtorzenia, dystans_odcinka_m, czas_odcinka_sek, przerwa_sek, opis)
        VALUES
            (:trening_id, :styl_id, :powtorzenia, :dystans_odcinka_m, :czas_odcinka_sek, :przerwa_sek, :opis);
    )");

    for (const auto& interwal : trening.interwaly) {
        queryInterwal.bindValue(":trening_id", noweTreningId);
        queryInterwal.bindValue(":styl_id", interwal.stylId);
        queryInterwal.bindValue(":powtorzenia", interwal.powtorzenia);
        queryInterwal.bindValue(":dystans_odcinka_m", interwal.dystansOdcinkaM);
        queryInterwal.bindValue(":czas_odcinka_sek", interwal.czasOdcinkaSek);
        queryInterwal.bindValue(":przerwa_sek", interwal.przerwaSek);
        queryInterwal.bindValue(":opis", interwal.opis);

        if (!queryInterwal.exec()) {
            qWarning() << "Blad dodawania interwalu:" << queryInterwal.lastError().text();
            db.rollback();
            return false;
        }
    }

    if (!db.commit()) {
        qWarning() << "Blad zatwierdzania transakcji treningu:" << db.lastError().text();
        db.rollback();
        return false;
    }

    return true;
}

QList<TreningPlywacki> RepPlywanie::pobierzTreningi(const QDate& od, const QDate& doDaty) const {
    QList<TreningPlywacki> lista;
    QSqlQuery query(baza->pobierzPolaczenie());

    if (od.isValid() && doDaty.isValid()) {
        query.prepare(R"(
            SELECT id, data, dlugosc_basenu_m, dystans_calkowity_m, notatki
            FROM TRENINGI_PLYWACKIE
            WHERE data BETWEEN :od AND :do_daty
            ORDER BY data ASC;
        )");
        query.bindValue(":od", od.toString(Qt::ISODate));
        query.bindValue(":do_daty", doDaty.toString(Qt::ISODate));
    } else {
        query.prepare(R"(
            SELECT id, data, dlugosc_basenu_m, dystans_calkowity_m, notatki
            FROM TRENINGI_PLYWACKIE
            ORDER BY data ASC;
        )");
    }

    if (!query.exec()) {
        qWarning() << "Blad pobierania treningow plywackich:" << query.lastError().text();
        return lista;
    }

    while (query.next()) {
        TreningPlywacki t;
        t.id = query.value("id").toInt();
        t.data = QDate::fromString(query.value("data").toString(), Qt::ISODate);
        t.dlugoscBasenuM = query.value("dlugosc_basenu_m").toInt();
        t.dystansCalkowityM = query.value("dystans_calkowity_m").toInt();
        t.notatki = query.value("notatki").toString();
        t.interwaly = pobierzInterwalyTreningu(t.id);
        lista.append(t);
    }

    return lista;
}

QList<InterwalPlywacki> RepPlywanie::pobierzInterwalyTreningu(int treningId) const {
    QList<InterwalPlywacki> lista;
    QSqlQuery query(baza->pobierzPolaczenie());
    query.prepare(R"(
        SELECT id, trening_id, styl_id, powtorzenia, dystans_odcinka_m, czas_odcinka_sek, przerwa_sek, opis
        FROM INTERWALY_PLYWACKIE
        WHERE trening_id = :trening_id
        ORDER BY id ASC;
    )");
    query.bindValue(":trening_id", treningId);

    if (!query.exec()) {
        qWarning() << "Blad pobierania interwalow:" << query.lastError().text();
        return lista;
    }

    while (query.next()) {
        InterwalPlywacki i;
        i.id = query.value("id").toInt();
        i.treningId = query.value("trening_id").toInt();
        i.stylId = query.value("styl_id").toInt();
        i.powtorzenia = query.value("powtorzenia").toInt();
        i.dystansOdcinkaM = query.value("dystans_odcinka_m").toInt();
        i.czasOdcinkaSek = query.value("czas_odcinka_sek").toDouble();
        i.przerwaSek = query.value("przerwa_sek").toInt();
        i.opis = query.value("opis").toString();
        lista.append(i);
    }

    return lista;
}

bool RepPlywanie::usunTrening(int id) const {
    QSqlQuery query(baza->pobierzPolaczenie());
    query.prepare("DELETE FROM TRENINGI_PLYWACKIE WHERE id = :id;");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qWarning() << "Blad usuwania treningu plywackiego:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

bool RepPlywanie::dodajZawody(const Zawody& zawody) const {
    QSqlDatabase db = baza->pobierzPolaczenie();

    if (!db.transaction()) {
        qWarning() << "Nie udalo sie rozpoczac transakcji:" << db.lastError().text();
        return false;
    }

    QSqlQuery queryZawody(db);
    queryZawody.prepare(R"(
        INSERT INTO ZAWODY (nazwa, typ_startu, data, dlugosc_basenu_m)
        VALUES (:nazwa, :typ_startu, :data, :dlugosc_basenu_m);
    )");
    queryZawody.bindValue(":nazwa", zawody.nazwa);
    queryZawody.bindValue(":typ_startu", zawody.typStartu);
    queryZawody.bindValue(":data", zawody.data.toString(Qt::ISODate));
    queryZawody.bindValue(":dlugosc_basenu_m", zawody.dlugoscBasenuM);

    if (!queryZawody.exec()) {
        qWarning() << "Blad dodawania zawodow:" << queryZawody.lastError().text();
        db.rollback();
        return false;
    }

    const int noweZawodyId = queryZawody.lastInsertId().toInt();

    QSqlQuery queryWynik(db);
    queryWynik.prepare(R"(
        INSERT INTO WYNIKI_ZAWODOW (zawody_id, styl_id, dystans_m, czas_sek)
        VALUES (:zawody_id, :styl_id, :dystans_m, :czas_sek);
    )");

    for (const auto& wynik : zawody.wyniki) {
        queryWynik.bindValue(":zawody_id", noweZawodyId);
        queryWynik.bindValue(":styl_id", wynik.stylId);
        queryWynik.bindValue(":dystans_m", wynik.dystansM);
        queryWynik.bindValue(":czas_sek", wynik.czasSek);

        if (!queryWynik.exec()) {
            qWarning() << "Blad dodawania wyniku zawodow:" << queryWynik.lastError().text();
            db.rollback();
            return false;
        }
    }

    if (!db.commit()) {
        qWarning() << "Blad zatwierdzania transakcji zawodow:" << db.lastError().text();
        db.rollback();
        return false;
    }

    return true;
}

QList<Zawody> RepPlywanie::pobierzZawody(const QDate& od, const QDate& doDaty) const {
    QList<Zawody> lista;
    QSqlQuery query(baza->pobierzPolaczenie());

    if (od.isValid() && doDaty.isValid()) {
        query.prepare(R"(
            SELECT id, nazwa, typ_startu, data, dlugosc_basenu_m
            FROM ZAWODY
            WHERE data BETWEEN :od AND :do_daty
            ORDER BY data ASC;
        )");
        query.bindValue(":od", od.toString(Qt::ISODate));
        query.bindValue(":do_daty", doDaty.toString(Qt::ISODate));
    } else {
        query.prepare(R"(
            SELECT id, nazwa, typ_startu, data, dlugosc_basenu_m
            FROM ZAWODY
            ORDER BY data ASC;
        )");
    }

    if (!query.exec()) {
        qWarning() << "Blad pobierania zawodow:" << query.lastError().text();
        return lista;
    }

    while (query.next()) {
        Zawody z;
        z.id = query.value("id").toInt();
        z.nazwa = query.value("nazwa").toString();
        z.typStartu = query.value("typ_startu").toString();
        z.data = QDate::fromString(query.value("data").toString(), Qt::ISODate);
        z.dlugoscBasenuM = query.value("dlugosc_basenu_m").toInt();
        z.wyniki = pobierzWynikiZawodow(z.id);
        lista.append(z);
    }

    return lista;
}

QList<WynikZawodow> RepPlywanie::pobierzWynikiZawodow(int zawodyId) const {
    QList<WynikZawodow> lista;
    QSqlQuery query(baza->pobierzPolaczenie());
    query.prepare(R"(
        SELECT id, zawody_id, styl_id, dystans_m, czas_sek
        FROM WYNIKI_ZAWODOW
        WHERE zawody_id = :zawody_id
        ORDER BY id ASC;
    )");
    query.bindValue(":zawody_id", zawodyId);

    if (!query.exec()) {
        qWarning() << "Blad pobierania wynikow zawodow:" << query.lastError().text();
        return lista;
    }

    while (query.next()) {
        WynikZawodow w;
        w.id = query.value("id").toInt();
        w.zawodyId = query.value("zawody_id").toInt();
        w.stylId = query.value("styl_id").toInt();
        w.dystansM = query.value("dystans_m").toInt();
        w.czasSek = query.value("czas_sek").toDouble();
        lista.append(w);
    }

    return lista;
}

bool RepPlywanie::usunZawody(int id) const {
    QSqlQuery query(baza->pobierzPolaczenie());
    query.prepare("DELETE FROM ZAWODY WHERE id = :id;");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qWarning() << "Blad usuwania zawodow:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}
