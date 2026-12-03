#pragma once
#include <string>
#include <vector>

using namespace std;

class AgenteViajero
{
private:
	static int N;
	static long long mejorCosto;
	static vector<int> mejorRuta;
	static long long ramasPodadas;
	static vector<int> minArista;

	static void hacertsp(const vector<vector<int>>& d, int actual, int visitados, long long costo, long long restante, vector<int>& ruta);

public:
	static void UtilizarAgenteViajero(const wstring& arch);
};

