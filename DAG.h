#pragma once
#include <cstdint>
#include <string>
#include <vector>

using namespace std;

class DAG
{
private:
  static constexpr int MAX_V = INT32_MAX / 2;

  static bool ordenTopologico(const vector<vector<pair<int, int>>>& ady, const int nt, vector<int>& orden);
  static bool mtddag(const vector<vector<pair<int, int>>>& ady, const int nt, const vector<int>& orden, const int inic, const int fin, vector<int>& ruta, int& costo);

public:
  static void UtilizarDAG(const wstring& arch);
};

