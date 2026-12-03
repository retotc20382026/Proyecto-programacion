#include "AgenteViajero.h"
#include "LecturaArchivo.h"


#include <iostream>
#include <vector>
#include <climits>
using namespace std;

constexpr int INF = INT_MAX / 4;

int AgenteViajero::N = 0;
long long AgenteViajero::mejorCosto = INF;
vector<int> AgenteViajero::mejorRuta;
long long AgenteViajero::ramasPodadas = 0;
vector<int> AgenteViajero::minArista;

void AgenteViajero::hacertsp(const vector<vector<int>>& d, int actual, int visitados,long long costo, long long restante, vector<int>& ruta) {
    if (costo + restante >= mejorCosto) {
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
        long long nuevoRestante = restante - minArista[actual];
        if (parcial + nuevoRestante >= mejorCosto) {
            ++ramasPodadas; // poda
            continue;
        }

        ruta.push_back(sig);
        hacertsp(d, sig, visitados | (1 << sig), parcial, nuevoRestante, ruta);
        ruta.pop_back();
    }
}

void AgenteViajero::UtilizarAgenteViajero(const wstring& arch) {
    vector<vector<int>> d;
    if (!LecturaArchivo::leerAgenteViajero(arch, d) || d.size() < 2) {
        cout << "Matriz invalida\n";
        return;
    }
    N = d.size();
    if (N > 30) {
        cout << "Demasiados nodos (maximo 30)\n";
        return;
    }

       for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i != j && d[i][j] < 0) d[i][j] = INF;
        }
    }

    minArista.assign(N, INF);
    long long restante = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i != j && d[i][j] < minArista[i]) minArista[i] = d[i][j];
        }
        restante += minArista[i];
    }

    mejorCosto = INF;
    mejorRuta.clear();
    ramasPodadas = 0;
    vector<int> ruta = { 0 };
    hacertsp(d, 0, 1, 0, restante, ruta);

    if (mejorCosto >= INF) {
        cout << "No existe un ciclo que pase por todos los nodos\n";
        return;
    }
    cout << "Ruta optima: ";
    for (size_t i = 0; i < mejorRuta.size(); i++) {
        cout << mejorRuta[i];
        if (i + 1 < mejorRuta.size()) cout << " -> ";
    }
    cout << "\nCosto total: " << mejorCosto << "\n";
    cout << "Ramas podadas: " << ramasPodadas << "\n";
}
