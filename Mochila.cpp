#include "Mochila.h"
#include "LecturaArchivo.h"

#include <vector>
#include <cmath>
#include <iostream>
#include <algorithm>


using namespace std;

struct Mochila::Objeto {
    int peso;
    float costo;
};

void Mochila::mtdmochila(const Objeto* objs, int n, int lim) {
    if (n > 0 && lim >= 0 && objs) {
        int tam = lim + 1;
        float* dp = new float[n*tam]();

        for (int j = 0; j <= lim; j++) {
            dp[0 * tam + j] = (objs[0].peso <= j) ? objs[0].costo : 0.0f;
        }

        for (int i = 1; i < n; i++) {
            for (int j = 0; j <= lim; j++) {
                dp[i * tam + j] = dp[(i - 1) * tam + j];
                if (objs[i].peso <= j) {
                    dp[i * tam + j] = std::max(dp[i * tam + j],objs[i].costo + dp[(i - 1) * tam + (j - objs[i].peso)]);
                }
            }
        }

        std::wcout << LecturaArchivo::stringawstring("Valor máximo: ") << dp[(n - 1) * tam + lim] << L"\n";
        std::cout << "Suministros cargados: ";

        int j = lim;
        for (int i = n - 1; i >= 0; i--) {
            bool incluido = false;

            if (i == 0) {
                incluido = (objs[0].peso <= j && std::fabs(dp[0 * tam + j] - objs[0].costo) < 1e-6f);
            }
            else {
                incluido = (std::fabs(dp[i * tam + j] - dp[(i - 1) * tam + j]) > 1e-6f);
            }

            if (incluido) {
                std::cout << i << " ";
                j -= objs[i].peso;
            }
        }
        std::cout << "\n";
        delete[] dp;
    }
}

void Mochila::UtilizarMochila(const wstring& arch) {
    int lim;
    wcout << LecturaArchivo::stringawstring("Ingresa el límite de la mochila:");
    cin >> lim;
    
    vector<int> pss;
    vector<float> cst;
    if (LecturaArchivo::leerMochila(arch, pss, cst)) {
        Objeto* objs = new Objeto[pss.size()];
        for (int i = 0; i < pss.size();i++) {
            objs[i].peso = pss[i];
            objs[i].costo = cst[i];
        }
        
        mtdmochila(objs, pss.size(), lim);
        delete[] objs;
    }
}
