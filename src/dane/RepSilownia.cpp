#include "RepSilownia.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

RepSilownia::RepSilownia(BazaDanych* baza)
    : baza(baza) {}

bool RepSilownia::dodajCwiczenie(const Cwiczenie& cwiczenie) const {
    QSqlQuery query(baza->pobierzPolaczenie());
    query.prepare(R"(
        INSERT INTO CWICZENIA (nazwa, kategoria)
        VALUES (:nazwa, :kategoria);
    )");
    query.bindValue(":nazwa", cwiczenie.nazwa);
    query.bindValue(":kategoria", cwiczenie.kategoria);

    if (!query.exec()) {
        qWarning() << "Blad dodawania cwiczenia:" << query.lastError().text();
        return false;
    }
    return true;
}

QList<Cwiczenie> RepSilownia::pobierzCwiczenia() const {
    QList<Cwiczenie> lista;
    QSqlQuery query(baza->pobierzPolaczenie());

    if (!query.exec("SELECT id, nazwa, kategoria FROM CWICZENIA ORDER BY nazwa ASC;")) {
        qWarning() << "Blad pobierania cwiczen:" << query.lastError().text();
        return lista;
    }

    while (query.next()) {
        Cwiczenie c;
        c.id = query.value("id").toInt();
        c.nazwa = query.value("nazwa").toString();
        c.kategoria = query.value("kategoria").toString();
        lista.append(c);
    }
    return lista;
}

bool RepSilownia::dodajTrening(const TreningSilowy& trening) const {
    QSqlDatabase db = baza->pobierzPolaczenie();

    if (!db.transaction()) {
        qWarning() << "Nie udalo sie rozpoczac transakcji:" << db.lastError().text();
        return false;
    }

    QSqlQuery queryTrening(db);
    queryTrening.prepare(R"(
        INSERT INTO TRENINGI_SILOWE (data, notatki)
        VALUES (:data, :notatki);
    )");
    queryTrening.bindValue(":data", trening.data.toString(Qt::ISODate));
    queryTrening.bindValue(":notatki", trening.notatki);

    if (!queryTrening.exec()) {
        qWarning() << "Blad dodawania treningu silowego:" << queryTrening.lastError().text();
        db.rollback();
        return false;
    }

    const int noweTreningId = queryTrening.lastInsertId().toInt();

    QSqlQuery queryWpis(db);
    queryWpis.prepare(R"(
        INSERT INTO WPISY_SILOWE (trening_id, cwiczenie_id, serie, powtorzenia, ciezar_kg)
        VALUES (:trening_id, :cwiczenie_id, :serie, :powtorzenia, :ciezar_kg);
    )");

    for (const auto& wpis : trening.wpisy) {
        queryWpis.bindValue(":trening_id", noweTreningId);
        queryWpis.bindValue(":cwiczenie_id", wpis.cwiczenieId);
        queryWpis.bindValue(":serie", wpis.serie);
        queryWpis.bindValue(":powtorzenia", wpis.powtorzenia);
        queryWpis.bindValue(":ciezar_kg", wpis.ciezarKg);

        if (!queryWpis.exec()) {
            qWarning() << "Blad dodawania wpisu silowego:" << queryWpis.lastError().text();
            db.rollback();
            return false;
        }
    }

    if (!db.commit()) {
        qWarning() << "Blad zatwierdzania transakcji:" << db.lastError().text();
        db.rollback();
        return false;
    }

    return true;
}

QList<TreningSilowy> RepSilownia::pobierzTreningi(const QDate& od, const QDate& doDaty) const {
    QList<TreningSilowy> lista;
    QSqlQuery query(baza->pobierzPolaczenie());

    if (od.isValid() && doDaty.isValid()) {
        query.prepare(R"(
            SELECT id, data, notatki
            FROM TRENINGI_SILOWE
            WHERE data BETWEEN :od AND :do_daty
            ORDER BY data ASC;
        )");
        query.bindValue(":od", od.toString(Qt::ISODate));
        query.bindValue(":do_daty", doDaty.toString(Qt::ISODate));
    } else {
        query.prepare(R"(
            SELECT id, data, notatki
            FROM TRENINGI_SILOWE
            ORDER BY data ASC;
        )");
    }

    if (!query.exec()) {
        qWarning() << "Blad pobierania treningow silowych:" << query.lastError().text();
        return lista;
    }

    while (query.next()) {
        TreningSilowy t;
        t.id = query.value("id").toInt();
        t.data = QDate::fromString(query.value("data").toString(), Qt::ISODate);
        t.notatki = query.value("notatki").toString();
        t.wpisy = pobierzWpisyTreningu(t.id);
        lista.append(t);
    }

    return lista;
}

QList<WpisSilowy> RepSilownia::pobierzWpisyTreningu(int treningId) const {
    QList<WpisSilowy> wpisy;
    QSqlQuery query(baza->pobierzPolaczenie());
    query.prepare(R"(
        SELECT id, trening_id, cwiczenie_id, serie, powtorzenia, ciezar_kg
        FROM WPISY_SILOWE
        WHERE trening_id = :trening_id
        ORDER BY id ASC;
    )");
    query.bindValue(":trening_id", treningId);

    if (!query.exec()) {
        qWarning() << "Blad pobierania wpisow silowych:" << query.lastError().text();
        return wpisy;
    }

    while (query.next()) {
        WpisSilowy w;
        w.id = query.value("id").toInt();
        w.treningId = query.value("trening_id").toInt();
        w.cwiczenieId = query.value("cwiczenie_id").toInt();
        w.serie = query.value("serie").toInt();
        w.powtorzenia = query.value("powtorzenia").toInt();
        w.ciezarKg = query.value("ciezar_kg").toDouble();
        wpisy.append(w);
    }

    return wpisy;
}

bool RepSilownia::usunTrening(int id) const {
    QSqlQuery query(baza->pobierzPolaczenie());
    query.prepare("DELETE FROM TRENINGI_SILOWE WHERE id = :id;");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qWarning() << "Blad usuwania treningu silowego:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}
