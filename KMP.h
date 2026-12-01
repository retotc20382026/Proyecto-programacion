#pragma once
#include <string>

using namespace std;

class KMP
{
private:
	static void metodopi(const string& cad, int* pi);
	static long long buscarKMP(const string& texto, const string& patron, int* pi);
public:
	static void UtilizarKMP(const wstring& arch);
};

