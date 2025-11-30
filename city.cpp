#include "city.h"

City::City(const QString &name) : name(name) {
}

QString City::getName() const {
    return name;
}
