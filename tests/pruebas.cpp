// Pruebas unitarias de los algoritmos del proyecto.
// Cada prueba escribe un archivo de datos temporal, simula la entrada del usuario,
// llama a la funcion publica Utilizar* del modulo y revisa lo que imprime.
// No requiere ninguna biblioteca externa: si alguna prueba falla, el programa
// termina con codigo 1 y GitHub Actions marca el Pull Request como fallido.

#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <filesystem>

#include "../LecturaArchivo.h"
#include "../Trie.h"
#include "../KMP.h"
#include "../Dijkstra.h"
#include "../Kruskal.h"
#include "../Mochila.h"
#include "../DAG.h"
#include "../FordFulkerson.h"
#include "../AgenteViajero.h"

namespace fs = std::filesystem;

static int pruebasCorridas = 0;
static int pruebasFallidas = 0;

// Escribe un archivo de datos en la carpeta temporal de pruebas
static void escribirArchivo(const std::string& nombre, const std::string& contenido) {
    std::ofstream archivo(LecturaArchivo::base / nombre, std::ios::binary);
    archivo << contenido;
}

// Ejecuta una funcion simulando lo que el usuario teclea y regresa todo lo que imprime
template <typename Funcion>
static std::string ejecutar(Funcion funcion, const std::string& entrada) {
    std::istringstream entradaSimulada(entrada);
    std::wistringstream entradaAncha(std::wstring(entrada.begin(), entrada.end()));
    std::ostringstream salida;
    std::wostringstream salidaAncha;

    auto* cinOriginal = std::cin.rdbuf(entradaSimulada.rdbuf());
    auto* wcinOriginal = std::wcin.rdbuf(entradaAncha.rdbuf());
    auto* coutOriginal = std::cout.rdbuf(salida.rdbuf());
    auto* wcoutOriginal = std::wcout.rdbuf(salidaAncha.rdbuf());

    funcion();

    std::cin.rdbuf(cinOriginal);
    std::wcin.rdbuf(wcinOriginal);
    std::cout.rdbuf(coutOriginal);
    std::wcout.rdbuf(wcoutOriginal);

    std::wstring ancha = salidaAncha.str();
    return salida.str() + std::string(ancha.begin(), ancha.end());
}

// Verifica que la salida contenga (o no contenga) un texto esperado
static void revisar(const std::string& nombre, const std::string& salida,
                    const std::string& texto, bool debeAparecer = true) {
    pruebasCorridas++;
    bool aparece = salida.find(texto) != std::string::npos;
    if (aparece == debeAparecer) {
        std::cout << "[ OK ]   " << nombre << "\n";
    } else {
        pruebasFallidas++;
        std::cout << "[FALLA]  " << nombre << "\n"
                  << "         se esperaba que " << (debeAparecer ? "apareciera" : "NO apareciera")
                  << ": \"" << texto << "\"\n"
                  << "         salida obtenida:\n" << salida << "\n";
    }
}

static void pruebasTrie() {
    escribirArchivo("trie.txt", "Juarez\nJuan\nHidalgo\nMorelos\nJuana\n");
    auto trie = [] { Trie::UtilizarTrie(L"trie.txt"); };

    std::string salida = ejecutar(trie, "Jua\n");
    revisar("Trie: el prefijo Jua encuentra Juan", salida, "Juan\n");
    revisar("Trie: el prefijo Jua encuentra Juarez", salida, "Juarez");
    revisar("Trie: el prefijo Jua no incluye Hidalgo", salida, "Hidalgo", false);

    // Datos de ejemplo del equipo (con Ñ y saltos de linea de Windows)
    escribirArchivo("trie.txt", "AA\r\nBA\r\nCCD\r\nLL\xC3\x91\r\nZWZ\r\n");
    salida = ejecutar(trie, "L\n");
    revisar("Trie (datos del equipo): el prefijo L encuentra la calle con Ñ", salida, "LL");
    revisar("Trie (datos del equipo): el prefijo L no incluye ZWZ", salida, "ZWZ", false);
    revisar("Trie (datos del equipo): el prefijo Z encuentra ZWZ", ejecutar(trie, "Z\n"), "ZWZ");

    salida = ejecutar(trie, "Xyz\n");
    revisar("Trie: un prefijo inexistente no da resultados", salida, "No hay resultados");
}

static void pruebasKMP() {
    escribirArchivo("kmp.txt", "ABABDABACDABABCABAB\n");
    auto kmp = [] { KMP::UtilizarKMP(L"kmp.txt"); };

    revisar("KMP: encuentra el patron en el indice 10",
            ejecutar(kmp, "ABABCABAB\n"), "indice: 10");
    revisar("KMP: patron al inicio del texto (indice 0)",
            ejecutar(kmp, "ABAB\n"), "indice: 0");
    revisar("KMP: patron que no existe",
            ejecutar(kmp, "ZZZ\n"), "No encontrado");

    // Datos de ejemplo del equipo
    escribirArchivo("kmp.txt", "VVRVBRRVARVVRRVARBBVRRRRV\n");
    revisar("KMP (datos del equipo): RRVAR aparece dos veces, reporta la primera (5)",
            ejecutar(kmp, "RRVAR\n"), "indice: 5\n");
    revisar("KMP (datos del equipo): BBV en el indice 17", ejecutar(kmp, "BBV\n"), "indice: 17\n");
    revisar("KMP (datos del equipo): patron al final del texto (20)",
            ejecutar(kmp, "RRRRV\n"), "indice: 20\n");
    revisar("KMP (datos del equipo): VVV no aparece", ejecutar(kmp, "VVV\n"), "No encontrado");
    revisar("KMP: patron mas largo que el texto", ejecutar(kmp, "VVRVBRRVARVVRRVARBBVRRRRVV\n"), "No encontrado");
}

static void pruebasDijkstra() {
    escribirArchivo("dijkstra.txt", "5 6\n0 1 4\n0 2 1\n2 1 2\n1 3 1\n2 3 5\n3 4 3\n");
    auto dijkstra = [] { Dijkstra::UtilizarDijkstra(L"dijkstra.txt"); };

    std::string salida = ejecutar(dijkstra, "0 4\n");
    revisar("Dijkstra: ruta mas corta de 0 a 4", salida, "0 -> 2 -> 1 -> 3 -> 4");
    revisar("Dijkstra: costo total de 0 a 4 es 7", salida, "Costo total: 7");

    // Datos de ejemplo del equipo (5 vertices, 6 aristas)
    escribirArchivo("dijkstra.txt", "5 6\n0 1 4\n0 2 8\n1 2 3\n1 4 6\n2 3 2\n4 3 10\n");
    salida = ejecutar(dijkstra, "0 3\n");
    revisar("Dijkstra (datos del equipo): de 0 a 3 rodea por 1 y 2", salida, "0 -> 1 -> 2 -> 3");
    revisar("Dijkstra (datos del equipo): costo de 0 a 3 es 9", salida, "Costo total: 9");
    revisar("Dijkstra (datos del equipo): de 2 a 4 pasa por 1, costo 9",
            ejecutar(dijkstra, "2 4\n"), "2 -> 1 -> 4\nCosto total: 9");

    escribirArchivo("dijkstra.txt", "4 1\n0 1 5\n");
    revisar("Dijkstra: nodo inalcanzable",
            ejecutar(dijkstra, "0 3\n"), "No hay ruta");
}

static void pruebasKruskal() {
    // Formato: "vertices aristas" y luego "origen destino costo" (nodos numericos)
    escribirArchivo("kruskal.txt", "5 6\n0 1 4\n0 2 1\n1 2 2\n1 3 5\n2 3 8\n3 4 3\n");
    auto kruskal = [] { Kruskal::UtilizarKruskal(L"kruskal.txt"); };

    std::string salida = ejecutar(kruskal, "");
    revisar("Kruskal: incluye la arista 0-2", salida, "0-2 (costo 1)");
    revisar("Kruskal: descarta la arista 2-3 (formaria ciclo)", salida, "2-3", false);
    revisar("Kruskal: presupuesto total 11", salida, "Presupuesto total: 11");
    revisar("Kruskal: grafo conexo, sin aviso de bosque", salida, "bosque", false);

    // Datos de ejemplo del equipo, convertidos a numeros (a=0, b=1, c=2, d=3)
    escribirArchivo("kruskal.txt", "4 5\n0 1 2\n0 2 5\n1 2 1\n1 3 7\n2 3 3\n");
    salida = ejecutar(kruskal, "");
    revisar("Kruskal (datos del equipo): incluye 1-2, la arista mas barata", salida, "1-2 (costo 1)");
    revisar("Kruskal (datos del equipo): descarta 0-2 (formaria ciclo)", salida, "0-2", false);
    revisar("Kruskal (datos del equipo): presupuesto total 6", salida, "Presupuesto total: 6");

    // Grafo no conexo: el nodo 3 no tiene aristas
    escribirArchivo("kruskal.txt", "4 2\n0 1 2\n1 2 3\n");
    revisar("Kruskal: grafo no conexo da aviso de bosque", ejecutar(kruskal, ""), "bosque");
}

static void pruebasMochila() {
    escribirArchivo("mochila.txt", "1 1.0\n3 4.0\n4 5.0\n5 7.0\n");
    auto mochila = [] { Mochila::UtilizarMochila(L"mochila.txt"); };

    revisar("Mochila: capacidad 7 da valor maximo 9",
            ejecutar(mochila, "7\n"), "ximo: 9\n");
    revisar("Mochila: capacidad 0 da valor maximo 0",
            ejecutar(mochila, "0\n"), "ximo: 0\n");

    // Datos de ejemplo del equipo (peso valor)
    escribirArchivo("mochila.txt", "3 45\n1 23\n8 33\n5 28\n");
    revisar("Mochila (datos del equipo): capacidad 4 da 68",
            ejecutar(mochila, "4\n"), "ximo: 68\n");
    revisar("Mochila (datos del equipo): capacidad 9 da 96 (no conviene el de peso 8)",
            ejecutar(mochila, "9\n"), "ximo: 96\n");
    revisar("Mochila (datos del equipo): capacidad 17 cabe todo, 129",
            ejecutar(mochila, "17\n"), "ximo: 129\n");
}

static void pruebasDAG() {
    // Datos de ejemplo del equipo (incluye una arista con peso negativo)
    escribirArchivo("dag.txt", "6 9\n0 1 5\n0 2 3\n1 2 2\n1 3 6\n2 3 7\n2 4 4\n2 5 2\n3 4 -1\n5 4 1\n");
    auto dag = [] { DAG::UtilizarDAG(L"dag.txt"); };

    std::string salida = ejecutar(dag, "0 4\n");
    revisar("DAG (datos del equipo): ruta mas corta de 0 a 4", salida, "0 -> 2 -> 5 -> 4");
    revisar("DAG (datos del equipo): costo de 0 a 4 es 6", salida, "Costo total: 6");
    revisar("DAG (datos del equipo): de 0 a 3 cuesta 10", ejecutar(dag, "0 3\n"), "Costo total: 10");
    revisar("DAG: sentido contrario no tiene ruta", ejecutar(dag, "4 0\n"), "No hay ruta");
    revisar("DAG: nodo fuera de rango", ejecutar(dag, "0 9\n"), "Nodo fuera de rango");

    // Datos de ejemplo del equipo con un ciclo 1 -> 2 -> 3 -> 1
    escribirArchivo("dag_ciclo.txt", "4 4\n0 1 1\n1 2 2\n2 3 3\n3 1 4\n");
    revisar("DAG (datos del equipo): detecta el ciclo",
            ejecutar([] { DAG::UtilizarDAG(L"dag_ciclo.txt"); }, "0 3\n"), "generan un ciclo");
}

static void pruebasFordFulkerson() {
    // Datos de ejemplo del equipo (red clasica, flujo maximo conocido de 23)
    escribirArchivo("fordfulkerson.txt",
        "6 10\n0 1 16\n0 2 13\n1 2 10\n2 1 4\n1 3 12\n3 2 9\n2 4 14\n4 3 7\n3 5 20\n4 5 4\n");
    auto ford = [] { FordFulkerson::UtilizarFordFulkerson(L"fordfulkerson.txt"); };

    revisar("Ford-Fulkerson (datos del equipo): flujo maximo de 0 a 5 es 23",
            ejecutar(ford, "0 5\n"), "evacuar: 23\n");
    revisar("Ford-Fulkerson (datos del equipo): flujo maximo de 0 a 3 es 19",
            ejecutar(ford, "0 3\n"), "evacuar: 19\n");
    revisar("Ford-Fulkerson: sin camino de 5 a 0 el flujo es 0",
            ejecutar(ford, "5 0\n"), "evacuar: 0\n");
    revisar("Ford-Fulkerson: fuente igual a sumidero es invalido",
            ejecutar(ford, "2 2\n"), "invalidos");
}

static void pruebasAgenteViajero() {
    // Datos de ejemplo del equipo (5 ciudades, matriz de distancias)
    escribirArchivo("agenteviajero.txt",
        "5\n0 3 4 2 7\n3 0 4 6 3\n4 4 0 5 8\n2 6 5 0 6\n7 3 8 6 0\n");
    auto viajero = [] { AgenteViajero::UtilizarAgenteViajero(L"agenteviajero.txt"); };

    std::string salida = ejecutar(viajero, "");
    revisar("Agente Viajero (datos del equipo): costo optimo 19", salida, "Costo total: 19");
    revisar("Agente Viajero (datos del equipo): regresa al origen", salida, "-> 0\n");

    // Calles de un solo sentido 0->1->2->3: no hay forma de regresar
    escribirArchivo("agenteviajero.txt", "4\n0 1 -1 -1\n-1 0 1 -1\n-1 -1 0 1\n-1 -1 -1 0\n");
    revisar("Agente Viajero: sin ciclo posible", ejecutar(viajero, ""), "No existe un ciclo");

    escribirArchivo("agenteviajero.txt", "1\n0\n");
    revisar("Agente Viajero: una sola ciudad es matriz invalida", ejecutar(viajero, ""), "Matriz invalida");
}

int main() {
    LecturaArchivo::base = fs::temp_directory_path() / "pruebas_proyecto";
    fs::create_directories(LecturaArchivo::base);

    pruebasTrie();
    pruebasKMP();
    pruebasDijkstra();
    pruebasKruskal();
    pruebasMochila();
    pruebasDAG();
    pruebasFordFulkerson();
    pruebasAgenteViajero();

    std::cout << "\n" << (pruebasCorridas - pruebasFallidas) << " de "
              << pruebasCorridas << " pruebas pasaron\n";
    return pruebasFallidas == 0 ? 0 : 1;
}
