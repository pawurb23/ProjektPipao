#include "BazaDanych.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QStringList>

BazaDanych::~BazaDanych() {
    if (db.isOpen()) { db.close(); }
}

bool BazaDanych::polacz(const QString& sciezkaPliku) {
    if (QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
        db = QSqlDatabase::database(QSqlDatabase::defaultConnection);
    } else {
        db = QSqlDatabase::addDatabase("QSQLITE");
    }

    db.setDatabaseName(sciezkaPliku);

    if (!db.open()) {
        qWarning() << "Nie udalo sie otworzyc bazy danych:" << db.lastError().text();
        return false;
    }

    QSqlQuery pragma(db);
    if (!pragma.exec("PRAGMA foreign_keys = ON;")) {
        qWarning() << "Blad wlaczania kluczy obcych:" << pragma.lastError().text();
        return false;
    }

    return true;
}

bool BazaDanych::inicjalizujTabele() const {
    const QStringList zapytaniaTworzace = {
        R"(
            CREATE TABLE IF NOT EXISTS STYLE_PLYWACKIE (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                nazwa TEXT NOT NULL UNIQUE
            );
        )",
        R"(
            CREATE TABLE IF NOT EXISTS TRENINGI_PLYWACKIE (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                data TEXT NOT NULL,
                dlugosc_basenu_m INTEGER NOT NULL,
                dystans_calkowity_m INTEGER NOT NULL,
                notatki TEXT
            );
        )",
        R"(
            CREATE TABLE IF NOT EXISTS INTERWALY_PLYWACKIE (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                trening_id INTEGER NOT NULL,
                styl_id INTEGER NOT NULL,
                powtorzenia INTEGER NOT NULL,
                dystans_odcinka_m INTEGER NOT NULL,
                czas_odcinka_sek REAL DEFAULT 0.0,
                przerwa_sek INTEGER DEFAULT 0,
                opis TEXT,
                FOREIGN KEY (trening_id) REFERENCES TRENINGI_PLYWACKIE(id) ON DELETE CASCADE,
                FOREIGN KEY (styl_id) REFERENCES STYLE_PLYWACKIE(id)
            );
        )",
        R"(
            CREATE TABLE IF NOT EXISTS ZAWODY (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                nazwa TEXT NOT NULL,
                typ_startu TEXT NOT NULL,
                data TEXT NOT NULL,
                dlugosc_basenu_m INTEGER NOT NULL
            );
        )",
        R"(
            CREATE TABLE IF NOT EXISTS WYNIKI_ZAWODOW (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                zawody_id INTEGER NOT NULL,
                styl_id INTEGER NOT NULL,
                dystans_m INTEGER NOT NULL,
                czas_sek REAL NOT NULL,
                FOREIGN KEY (zawody_id) REFERENCES ZAWODY(id) ON DELETE CASCADE,
                FOREIGN KEY (styl_id) REFERENCES STYLE_PLYWACKIE(id)
            );
        )",
        R"(
            CREATE TABLE IF NOT EXISTS TRENINGI_SILOWE (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                data TEXT NOT NULL,
                notatki TEXT
            );
        )",
        R"(
            CREATE TABLE IF NOT EXISTS CWICZENIA (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                nazwa TEXT NOT NULL UNIQUE,
                kategoria TEXT
            );
        )",
        R"(
            CREATE TABLE IF NOT EXISTS WPISY_SILOWE (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                trening_id INTEGER NOT NULL,
                cwiczenie_id INTEGER NOT NULL,
                serie INTEGER NOT NULL,
                powtorzenia INTEGER NOT NULL,
                ciezar_kg REAL NOT NULL,
                FOREIGN KEY (trening_id) REFERENCES TRENINGI_SILOWE(id) ON DELETE CASCADE,
                FOREIGN KEY (cwiczenie_id) REFERENCES CWICZENIA(id)
            );
        )",
        R"(
            CREATE TABLE IF NOT EXISTS OKRESY_PRZYGOTOWAWCZE (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                nazwa TEXT NOT NULL,
                data_od TEXT NOT NULL,
                data_do TEXT NOT NULL
            );
        )"
    };

    QSqlQuery query(db);
    for (const QString& sql : zapytaniaTworzace) {
        if (!query.exec(sql)) {
            qWarning() << "Blad tworzenia tabeli:" << query.lastError().text();
            return false;
        }
    }

    const QStringList domyslneStyle = {
        "dowolny", "klasyczny", "grzbietowy", "motylkowy", "zmienny"
    };

    query.prepare("INSERT OR IGNORE INTO STYLE_PLYWACKIE (nazwa) VALUES (:nazwa);");
    for (const QString& styl : domyslneStyle) {

        query.bindValue(":nazwa", styl);

        if (!query.exec()) {

            qWarning() << "Blad dodawania stylu:" << query.lastError().text();
            return false;
        }
    }

    return true;
}

QSqlDatabase BazaDanych::pobierzPolaczenie() const {
    return db;
}