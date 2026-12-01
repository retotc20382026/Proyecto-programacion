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
        int tmñ = lim + 1;
        float* dp = new float[n*tmñ]();

        for (int j = 0; j <= lim; j++) {
            dp[0 * tmñ + j] = (objs[0].peso <= j) ? objs[0].costo : 0.0f;
        }

        for (int i = 1; i < n; i++) {
            for (int j = 0; j <= lim; j++) {
                dp[i * tmñ + j] = dp[(i - 1) * tmñ + j];
                if (objs[i].peso <= j) {
                    dp[i * tmñ + j] = std::max(dp[i * tmñ + j],objs[i].costo + dp[(i - 1) * tmñ + (j - objs[i].peso)]);
                }
            }
        }

        std::cout << "Valor máximo: " << dp[(n - 1) * tmñ + lim] << "\n";
        std::cout << "Suministros cargados: ";

        int j = lim;
        for (int i = n - 1; i >= 0; i--) {
            bool incluido = false;

            if (i == 0) {
                incluido = (objs[0].peso <= j && std::fabs(dp[0 * tmñ + j] - objs[0].costo) < 1e-6f);
            }
            else {
                incluido = (std::fabs(dp[i * tmñ + j] - dp[(i - 1) * tmñ + j]) > 1e-6f);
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