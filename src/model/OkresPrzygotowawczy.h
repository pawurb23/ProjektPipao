#pragma once

#include <QDate>
#include <QString>

struct OkresPrzygotowawczy {
    int id = 0;
    QString nazwa;
    QDate dataOd;
    QDate dataDo;
};

