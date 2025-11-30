#ifndef ROUTE_H
#define ROUTE_H

#include "city.h"

class Route {
public:
    Route(City* source, City* destination, int cost);

    City* getSource() const;
    City* getDestination() const;
    int getCost() const;

private:
    City* source;
    City* destination;
    int cost;
};

#endif // ROUTE_H
