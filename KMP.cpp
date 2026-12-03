#include "KMP.h"
#include "LecturaArchivo.h"

#include <iostream>
#include <string>
#include <vector>


using namespace std;

void KMP::metodopi(const string& cad, int* pi) {
    for (int i = 1; i < cad.size(); i++) {
        int j = pi[i - 1];
        while (j > 0 && cad[i] != cad[j]) {
            j = pi[j - 1];
        }
        if (cad[i] == cad[j]) {
            j++;
        }
        pi[i] = j;
    }
}

long long KMP::buscarKMP(const string& texto, const string& patron, int* pi) {
    if (patron.size() > 0 && patron.size() <= texto.size()) {
        KMP::metodopi(patron, pi);

        long long j = 0;
        for (long long i = 0; i < texto.size(); i++) {
            while (j > 0 && texto[i] != patron[j]) {
                j = pi[j - 1];
            }
            if (texto[i] == patron[j]) {
                j++;
            }
            if (j == patron.size()) {
                return i - patron.size() + 1;
            }
        }
    }
    return -1;
}

void KMP::UtilizarKMP(const wstring& arch) {
    string texto = LecturaArchivo::leerKMP(arch);
    cout << "Ingresa un patrón que esté formado por V, R y B:";
    string patron = "";
    cin >> patron;

    int* pi = new int[patron.size()]();
    long long idx = buscarKMP(texto, patron, pi);
    delete[] pi;
    if (idx != -1) {
        cout << "El patrón está en el indice: " << idx << "\n";
    }
    else {
        cout << "No encontrado\n";
    }
        
}