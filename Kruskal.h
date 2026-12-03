#pragma once
#include <string>
#include <vector>

class Kruskal
{
private:
	struct Arista {
		char n1, n2;
		int costo;
	};
	static std::vector<int> padre;
	static int encontrar(int x);
	static bool unir(int a, int b);
	static void mtdkruskal(std::vector<Arista>& aristas, int vertices);
public:
	static void UtilizarKruskal(const std::wstring& arch);
};

