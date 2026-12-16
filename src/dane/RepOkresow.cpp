#include "RepOkresow.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>

RepOkresow::RepOkresow(BazaDanych* baza)
    : baza(baza) {}

bool RepOkresow::dodajOkres(const OkresPrzygotowawczy& okres) const {
    QSqlQuery query(baza->pobierzPolaczenie());
    query.prepare(R"(
        INSERT INTO OKRESY_PRZYGOTOWAWCZE (nazwa, data_od, data_do)
        VALUES (:nazwa, :data_od, :data_do);
    )");
    query.bindValue(":nazwa", okres.nazwa);
    query.bindValue(":data_od", okres.dataOd.toString(Qt::ISODate));
    query.bindValue(":data_do", okres.dataDo.toString(Qt::ISODate));

    if (!query.exec()) {
        qWarning() << "Blad dodawania okresu:" << query.lastError().text();
        return false;
    }
    return true;
}

QList<OkresPrzygotowawczy> RepOkresow::pobierzOkresy() const {
    QList<OkresPrzygotowawczy> lista;
    QSqlQuery query(baza->pobierzPolaczenie());

    if (!query.exec("SELECT id, nazwa, data_od, data_do FROM OKRESY_PRZYGOTOWAWCZE ORDER BY data_od ASC;")) {
        qWarning() << "Blad pobierania okresow:" << query.lastError().text();
        return lista;
    }

    while (query.next()) {
        OkresPrzygotowawczy okres;
        okres.id = query.value("id").toInt();
        okres.nazwa = query.value("nazwa").toString();
        okres.dataOd = QDate::fromString(query.value("data_od").toString(), Qt::ISODate);
        okres.dataDo = QDate::fromString(query.value("data_do").toString(), Qt::ISODate);
        lista.append(okres);
    }

    return lista;
}

bool RepOkresow::usunOkres(int id) const {
    QSqlQuery query(baza->pobierzPolaczenie());
    query.prepare("DELETE FROM OKRESY_PRZYGOTOWAWCZE WHERE id = :id;");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qWarning() << "Blad usuwania okresu:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}
