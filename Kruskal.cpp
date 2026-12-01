#include "Kruskal.h"
#include "LecturaArchivo.h"


#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;


int padre[256];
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

void Kruskal::mtdkruskal(vector<Arista>& aristas) {
    sort(aristas.begin(), aristas.end(),[](const Arista& x, const Arista& y) { return x.costo < y.costo; });

    for (int i = 'a'; i <= 'z'; i++) { 
        padre[i] = i; 
    }

    int presupuesto = 0;
    cout << "Aristas del MST:\n";
    for (auto& a : aristas) {
        if (unir(a.n1, a.n2)) {
            cout << a.n1 << "-" << a.n2 << " (costo " << a.costo << ")\n";
            presupuesto += a.costo;
        }
    }
    cout << "Presupuesto total: " << presupuesto << "\n";
}

void Kruskal::UtilizarKruskal(const wstring& arch) {
    vector<char> inic;
    vector<char> fin;
    vector<int> nums;
    if (LecturaArchivo::leerKruskal(arch, inic, fin, nums)) {
        vector<Arista> aristas;
        for (int i = 0; i < inic.size();i++) {
            aristas.push_back(Arista{inic[i],fin[i],nums[i]});
        }
        mtdkruskal(aristas);
    }
}