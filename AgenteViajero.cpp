#include "AgenteViajero.h"
#include "LecturaArchivo.h"


#include <iostream>
#include <vector>
#include <climits>
using namespace std;

constexpr int INF = INT_MAX / 4;

long long mejorCosto;
vector<int> mejorRuta;
long long ramasPodadas = 0;

void AgenteViajero::hacertsp(const vector<vector<int>>& d, int actual, int visitados,long long costo, vector<int>& ruta) {
    if (costo >= mejorCosto) {
        ++ramasPodadas;
        return;
    }

    if ((int)ruta.size() == N) {
        if (d[actual][0] >= INF) return;
        long long total = costo + d[actual][0]; // cerrar ciclo
        if (total < mejorCosto) {
            mejorCosto = total;
            mejorRuta = ruta;
            mejorRuta.push_back(0); // mostrar regreso al inicio
        }
        return;
    }

    for (int sig = 0; sig < N; ++sig) {
        if (visitados & (1 << sig)) continue;
        if (d[actual][sig] >= INF) continue;

        long long parcial = costo + d[actual][sig];
        if (parcial >= mejorCosto) {
            ++ramasPodadas; // poda
            continue;
        }

        ruta.push_back(sig);
        tsp(d, sig, visitados | (1 << sig), parcial, ruta);
        ruta.pop_back();
    }
}

void AgenteViajero::UtilizarAgenteViajero(const wstring& arch) {

}