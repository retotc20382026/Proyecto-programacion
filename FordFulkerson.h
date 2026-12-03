#pragma once
#include <string>
#include <vector>

using namespace std;

class FordFulkerson
{
private:
    static bool bfs(const int* resid, const int nt, const int fuente, const int sumidero, int* padre);
    static int mtdfordfulkerson(int* resid, const int nt, const int fuente, const int sumidero);
public:
    static void UtilizarFordFulkerson(const wstring& arch);
};
};

