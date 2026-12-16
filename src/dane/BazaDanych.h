#pragma once

#include <QSqlDatabase>
#include <QString>

class BazaDanych {
public:
    BazaDanych() = default;
    ~BazaDanych();

    bool polacz(const QString& sciezkaPliku);
    bool inicjalizujTabele() const;
    QSqlDatabase pobierzPolaczenie() const;

private:
    QSqlDatabase db;
};