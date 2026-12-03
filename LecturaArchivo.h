
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;


namespace fs = std::filesystem;

class LecturaArchivo
{
private:
	static bool terminaconCSV(const std::wstring& str);
	static bool leerarchivo(const fs::path& ruta, std::string& cad);
	
public:
	static wstring stringawstring(const string& s);
	static bool leerDAG(const wstring& arch, int& vertices, vector<vector<pair<int, int>>>& ady);
	static bool leerFordFulkerson(const wstring& arch, int& vertices, vector<int>& cap);
	static fs::path base;
	static fs::path directorioBase(const char* argv0);
	static vector<wstring> leerTrie(const wstring& arch);
	static string leerKMP(const wstring& arch);
	static bool leerDijkstra(const wstring& arch, int& vertices, int& aristas,vector<vector<pair<int, int>>>& ady);
	static bool leerKruskal(const wstring& arch, int& vertices, vector<int>& inic, vector<int>& fin, vector<int>& nums);
	static bool leerMochila(const wstring& arch, vector<int>& pss, vector<float>& cst);
	static bool leerAgenteViajero(const wstring& arch, vector<vector<int>>& mat);
};

