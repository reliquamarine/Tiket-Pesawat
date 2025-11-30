#ifndef CITY_H
#define CITY_H

#include <QString>
#include <QVector>

class City {
public:
    City(const QString &name);
    QString getName() const;

private:
    QString name;
};
#endif // CITY_H
