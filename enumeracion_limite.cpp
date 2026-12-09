// Enumeracion exhaustiva del Entregable 1, con limite de tiempo por instancia.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

void solve(const string& nombre, double bks, double limite) {
    ifstream f(nombre + ".vrp");
    if (!f) { printf("%s: no se encontro el archivo %s.vrp\n", nombre.c_str(), nombre.c_str()); return; }

    int n = 0, cap = 0, depot = 1;
    string token;
    vector<pair<double, double>> coords;
    vector<int> demand;
    auto valor = [&]() { string v; f >> v; if (v == ":") f >> v; return stoi(v); };

    // Lectura de parametros y secciones del archivo TSPLIB
    while (f >> token) {
        if (token == "DIMENSION" || token == "DIMENSION:") {
            n = valor(); coords.resize(n + 1); demand.resize(n + 1);
        } else if (token == "CAPACITY" || token == "CAPACITY:") {
            cap = valor();
        } else if (token == "NODE_COORD_SECTION") {
            for (int i = 0; i < n; i++) { int id; double x, y; f >> id >> x >> y; coords[id] = {x, y}; }
        } else if (token == "DEMAND_SECTION") {
            for (int i = 0; i < n; i++) { int id, d; f >> id >> d; demand[id] = d; }
        } else if (token == "DEPOT_SECTION") {
            f >> depot; break;
        }
    }

    // Distancias euclidianas (redondeadas en las instancias X)
    bool redondear = nombre.rfind("X-", 0) == 0;
    vector<vector<double>> dist(n + 1, vector<double>(n + 1, 0.0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            dist[i][j] = hypot(coords[i].first - coords[j].first, coords[i].second - coords[j].second);
            if (redondear) dist[i][j] = floor(dist[i][j] + 0.5);
        }

    vector<int> clients;
    for (int i = 1; i <= n; i++)
        if (i != depot) clients.push_back(i);

    double best_cost = 1e18;
    int best_routes = 0;
    unsigned long long revisadas = 0;
    bool completa = true;
    auto start = chrono::steady_clock::now();
    auto segundos = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - start).count(); };

    do {
        double current_cost = 0;
        int current_load = 0, prev = depot, routes = 1;
        for (int u : clients) {
            if (current_load + demand[u] > cap) {   // cerrar ruta y regresar al deposito
                current_cost += dist[prev][depot];
                prev = depot;
                current_load = 0;
                routes++;
            }
            current_cost += dist[prev][u];
            current_load += demand[u];
            prev = u;
        }
        current_cost += dist[prev][depot];
        if (current_cost < best_cost) { best_cost = current_cost; best_routes = routes; }

        revisadas++;
        if ((revisadas & 1023) == 0 && segundos() >= limite) { completa = false; break; }
    } while (next_permutation(clients.begin(), clients.end()));

    printf("%-11s | costo = %.2f | GAP = %.2f %% | rutas = %d | permutaciones = %llu | tiempo = %.2f s | %s\n",
           nombre.c_str(), best_cost, (best_cost - bks) / bks * 100.0, best_routes, revisadas, segundos(),
           completa ? "completa" : "limite de tiempo");
    fflush(stdout);
}

int main(int argc, char** argv) {
    double limite = argc > 1 ? stod(argv[1]) : 60.0;   // segundos por instancia
    solve("CMT1", 524.61, limite);
    solve("CMT2", 835.26, limite);
    solve("CMT12", 819.56, limite);
    solve("CMT11", 1042.11, limite);
    solve("X-n280-k17", 33503, limite);
}
