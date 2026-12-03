#include "FordFulkerson.h"
#include "LecturaArchivo.h"

#include <iostream>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

bool FordFulkerson::bfs(const int* resid, const int nt, const int fuente, const int sumidero, int* padre) {
    bool* visitado = new bool[nt]();
    queue<int> q;
    q.push(fuente);
    visitado[fuente] = true;
    padre[fuente] = -1;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v = 0; v < nt; v++) {
            if (!visitado[v] && resid[u * nt + v] > 0) {
                padre[v] = u;
                visitado[v] = true;
                if (v == sumidero) {
                    delete[] visitado;
                    return true;
                }
                q.push(v);
            }
        }
    }
    delete[] visitado;
    return false;
}

int FordFulkerson::mtdfordfulkerson(int* resid, const int nt, const int fuente, const int sumidero) {
    int* padre = new int[nt];
    int flujoMax = 0;

    while (bfs(resid, nt, fuente, sumidero, padre)) {
        int flujo = INT_MAX;
        for (int v = sumidero; v != fuente; v = padre[v]) {
            int u = padre[v];
            flujo = min(flujo, resid[u * nt + v]);
        }
        for (int v = sumidero; v != fuente; v = padre[v]) {
            int u = padre[v];
            resid[u * nt + v] -= flujo;
            resid[v * nt + u] += flujo;
        }
        flujoMax += flujo;
    }

    delete[] padre;
    return flujoMax;
}

void FordFulkerson::UtilizarFordFulkerson(const wstring& arch) {
    int vertices;
    vector<int> cap;
    if (LecturaArchivo::leerFordFulkerson(arch, vertices, cap)) {
        int fuente, sumidero;
        cout << "Ingresa el nodo de origen y de destino con índice basado en 0:";
        cin >> fuente >> sumidero;
        if (fuente < 0 || fuente >= vertices || sumidero < 0 || sumidero >= vertices || fuente == sumidero) {
            cout << "Fuente o sumidero invalidos\n";
            return;
        }
        int flujo = mtdfordfulkerson(cap.data(), vertices, fuente, sumidero);
        cout << "Maximo de vehiculos por hora que se pueden evacuar: " << flujo << "\n";
    }
}
