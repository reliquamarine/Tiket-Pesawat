#include "graph.h"
#include <QDebug>
#include <queue>
#include <limits>

Graph::Graph() {}

Graph::~Graph() {
    qDeleteAll(cities);
    qDeleteAll(routes);
}

void Graph::addCity(const QString &cityName) {
    if (!cities.contains(cityName)) {
        cities[cityName] = new City(cityName);
    }
}

void Graph::addRoute(const QString &sourceName, const QString &destName, int cost) {
    if (cities.contains(sourceName) && cities.contains(destName)) {
        routes.append(new Route(cities[sourceName], cities[destName], cost));
        // Add reverse route for undirected graph
        routes.append(new Route(cities[destName], cities[sourceName], cost));
    }
}

QVector<QString> Graph::findShortestPath(const QString &source, const QString &destination, int &totalCost) {
    QMap<QString, int> distance;
    QMap<QString, QString> previous;
    QSet<QString> unvisited;

    // Initialize distances
    for (const QString &city : cities.keys()) {
        distance[city] = (city == source) ? 0 : std::numeric_limits<int>::max();
        unvisited.insert(city);
    }

    while (!unvisited.isEmpty()) {
        // Find unvisited node with minimum distance
        QString current;
        int minDist = std::numeric_limits<int>::max();
        for (const QString &city : unvisited) {
            if (distance[city] <= minDist) {
                minDist = distance[city];
                current = city;
            }
        }

        if (current == destination || minDist == std::numeric_limits<int>::max()) {
            break;
        }

        unvisited.remove(current);

        // Update distances to neighbors
        for (Route *route : routes) {
            if (route->getSource()->getName() == current) {
                QString neighbor = route->getDestination()->getName();
                if (unvisited.contains(neighbor)) {
                    int alt = distance[current] + route->getCost();
                    if (alt < distance[neighbor]) {
                        distance[neighbor] = alt;
                        previous[neighbor] = current;
                    }
                }
            }
        }
    }

    // Reconstruct path
    QVector<QString> path;
    if (distance[destination] == std::numeric_limits<int>::max()) {
        totalCost = -1; // No path found
        return path;
    }

    totalCost = distance[destination];
    QString current = destination;
    while (current != source) {
        path.prepend(current);
        current = previous[current];
    }
    path.prepend(source);

    return path;
}

QVector<QString> Graph::getAllCities() const {
    QVector<QString> cityNames;
    for (const QString &city : cities.keys()) {
        cityNames.append(city);
    }
    std::sort(cityNames.begin(), cityNames.end());
    return cityNames;
}

void Graph::initializeGraph() {
    // Add major Indonesian cities from all provinces
    QStringList indonesianCities = {
        // Sumatera
        "Banda Aceh", "Medan", "Pekanbaru", "Padang", "Jambi", "Palembang",
        "Bengkulu", "Bandar Lampung", "Pangkal Pinang", "Tanjung Pinang",

        // Java
        "Jakarta", "Bandung", "Semarang", "Yogyakarta", "Surabaya", "Banten",
        "Bogor", "Malang", "Surakarta", "Tangerang", "Depok", "Bekasi",

        // Kalimantan
        "Pontianak", "Palangkaraya", "Banjarmasin", "Samarinda", "Balikpapan",
        "Tanjung Selor", "Tanjung Redeb", "Nanga Bulik", "Pangkalan Bun",

        // Sulawesi
        "Manado", "Gorontalo", "Palu", "Makassar", "Kendari", "Mamuju",
        "Bitung", "Parepare", "Palopo", "Bau-Bau", "Kotamobagu",

        // Bali & Nusa Tenggara
        "Denpasar", "Mataram", "Kupang", "Bima", "Labuan Bajo", "Ende",
        "Ruteng", "Waingapu", "Atambua", "Maumere",

        // Maluku & Papua
        "Ambon", "Ternate", "Tidore", "Sofifi", "Manokwari", "Jayapura",
        "Merauke", "Biak", "Sorong", "Timika"
    };

    // Add all cities
    for (const QString &city : indonesianCities) {
        addCity(city);
    }

    // Add some sample routes with costs (in thousands)
    // Sumatera routes
    addRoute("Medan", "Pekanbaru", 1200);
    addRoute("Medan", "Padang", 1500);
    addRoute("Pekanbaru", "Jambi", 1100);
    addRoute("Padang", "Jambi", 1300);
    addRoute("Jambi", "Palembang", 800);
    addRoute("Palembang", "Bengkulu", 900);
    addRoute("Palembang", "Bandar Lampung", 700);

    // Java routes
    addRoute("Jakarta", "Bandung", 300);
    addRoute("Jakarta", "Semarang", 500);
    addRoute("Jakarta", "Yogyakarta", 600);
    addRoute("Jakarta", "Surabaya", 800);
    addRoute("Bandung", "Semarang", 450);
    addRoute("Semarang", "Yogyakarta", 200);
    addRoute("Yogyakarta", "Surabaya", 300);
    addRoute("Surabaya", "Malang", 100);

    // Inter-island routes
    addRoute("Medan", "Jakarta", 1800);
    addRoute("Palembang", "Jakarta", 700);
    addRoute("Surabaya", "Denpasar", 400);
    addRoute("Surabaya", "Makassar", 900);
    addRoute("Denpasar", "Mataram", 200);
    addRoute("Makassar", "Kendari", 500);
    addRoute("Makassar", "Palu", 600);
    addRoute("Palu", "Manado", 700);
    addRoute("Manado", "Ternate", 800);
    addRoute("Jayapura", "Sorong", 1200);

    // Add more routes as needed...
}
