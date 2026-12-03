#include "DAG.h"
#include "LecturaArchivo.h"

#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

bool DAG::ordenTopologico(const vector<vector<pair<int, int>>>& ady, const int nt, vector<int>& orden) {
  orden.clear();
  int* gradoEntrada = new int[nt]();

  for (int u = 0; u < nt; u++) {
    for (auto[V, W] : ady[u]) {
      gradoEntrada[V]++;
    }
  }

  queue<int> q;
  for (int i = 0; i < nt; i++) {
    if (gradoEntrada[i] == 0) q.push(i);
  }

while (!q.empty()) {
        int u = q.front(); q.pop();
        orden.push_back(u);
        for (auto [v, w] : ady[u]) {
            gradoEntrada[v]--;
            if (gradoEntrada[v] == 0) q.push(v);
        }
    }

    delete[] gradoEntrada;
    return (int)orden.size() == nt;
}

bool DAG::mtddag(const vector<vector<pair<int, int>>>& ady, const int nt, const vector<int>& orden, const int inic, const int fin, vector<int>& ruta, int& costo) {
    ruta.clear();

    int* dist = new int[nt];
    int* prede = new int[nt];
    for (int i = 0; i < nt; i++) {
        dist[i] = MAX_V;
        prede[i] = -1;
    }
    dist[inic] = 0;

    for (int u : orden) {
        if (dist[u] == MAX_V) continue;
        for (auto [v, w] : ady[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prede[v] = u;
            }
        }
    }

    bool hayRuta = dist[fin] < MAX_V;
    if (hayRuta) {
        for (int v = fin; v != -1; v = prede[v]) {
            ruta.push_back(v);
        }
        reverse(ruta.begin(), ruta.end());
        costo = dist[fin];
    }
    delete[] dist;
    delete[] prede;
    return hayRuta;
}

void DAG::UtilizarDAG(const wstring& arch) {
    int vertices, inic, fin;
    vector<vector<pair<int, int>>> ady;
    if (LecturaArchivo::leerDAG(arch, vertices, ady)) {
        cout << "Ingresa el nodo de origen y de destino con índice basado en 0:";
        cin >> inic >> fin;
        if (inic < 0 || inic >= vertices || fin < 0 || fin >= vertices) {
            cout << "Nodo fuera de rango\n";
            return;
        }
        vector<int> ruta;
        int costo = 0;
        vector<int> orden;
        if (!ordenTopologico(ady, vertices, orden)) {
            cout << "Las calles de un sentido generan un ciclo, no aplica DAG\n";
            return;
        }
        if (mtddag(ady, vertices, orden, inic, fin, ruta, costo)) {
            cout << "Ruta: ";
            for (size_t i = 0; i < ruta.size(); i++) {
                cout << ruta[i];
                if (i + 1 < ruta.size()) cout << " -> ";
            }
            cout << "\nCosto total: " << costo << "\n";
        }
        else {
            cout << "No hay ruta\n";
        }
    }
}
