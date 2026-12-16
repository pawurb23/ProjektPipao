#pragma once

#include <QString>

struct WynikOperacji {
    bool sukces = true;
    QString komunikatBledu;

    static WynikOperacji ok() { return { true, "" }; }
    static WynikOperacji blad(const QString& komunikat) { return { false, komunikat }; }
};

