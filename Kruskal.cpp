#include "Kruskal.h"
#include "LecturaArchivo.h"

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<int> Kruskal::padre;

int Kruskal::encontrar(int x) {
    return padre[x] == x ? x : padre[x] = encontrar(padre[x]);
}
bool Kruskal::unir(int a, int b) {
    a = encontrar(a); b = encontrar(b);
    if (a != b) {
        padre[a] = b;
        return true;
    }
    return false;
}

void Kruskal::mtdkruskal(vector<Arista>& aristas, int vertices) {
    sort(aristas.begin(), aristas.end(), [](const Arista& x, const Arista& y) { return x.costo < y.costo; });

    padre.assign(vertices, 0);
    for (int i = 0; i < vertices; i++) {
        padre[i] = i;
    }

    int presupuesto = 0;
    int usadas = 0;
    cout << "Aristas del MST:\n";
    for (auto& a : aristas) {
        if (unir(a.n1, a.n2)) {
            cout << a.n1 << "-" << a.n2 << " (costo " << a.costo << ")\n";
            presupuesto += a.costo;
            usadas++;
        }
    }
    cout << "Presupuesto total: " << presupuesto << "\n";
    if (usadas != vertices - 1) {
        cout << "Aviso: el grafo no es conexo, el resultado es un bosque\n";
    }
}

void Kruskal::UtilizarKruskal(const wstring& arch) {
    int vertices;
    vector<int> inic;
    vector<int> fin;
    vector<int> nums;
    if (LecturaArchivo::leerKruskal(arch, vertices, inic, fin, nums)) {
        vector<Arista> aristas;
        for (int i = 0; i < inic.size(); i++) {
            aristas.push_back(Arista{ inic[i], fin[i], nums[i] });
        }
        mtdkruskal(aristas, vertices);
    }
}
