#ifndef GRAPH_H
#define GRAPH_H

#include <QString>
#include <QVector>
#include <QMap>
#include "city.h"
#include "route.h"

class Graph {
public:
    Graph();
    ~Graph();

    void addCity(const QString &cityName);
    void addRoute(const QString &sourceName, const QString &destName, int cost);
    QVector<QString> findShortestPath(const QString &source, const QString &destination, int &totalCost);
    QVector<QString> getAllCities() const;
    void initializeGraph();

private:
    QMap<QString, City*> cities;
    QVector<Route*> routes;

    struct Node {
        City* city;
        int cost;
        QStringList path;

        bool operator>(const Node& other) const {
            return cost > other.cost;
        }
    };
};

#endif // GRAPH_H
