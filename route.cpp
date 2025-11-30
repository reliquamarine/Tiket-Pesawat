#include "route.h"

Route::Route(City* source, City* destination, int cost) 
    : source(source), destination(destination), cost(cost) {
}

City* Route::getSource() const {
    return source;
}

City* Route::getDestination() const {
    return destination;
}

int Route::getCost() const {
    return cost;
}
