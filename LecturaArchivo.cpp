#include "LecturaArchivo.h"


#include <cstdint>
#include <map>


fs::path LecturaArchivo::base;

bool LecturaArchivo::terminaconCSV(const std::wstring& str) {
    std::wstring suffix = L".csv";
    if (str.length() < suffix.length()) return false;
    return str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0;
}

fs::path LecturaArchivo::directorioBase(const char* argv0) {
    std::error_code ec;
    fs::path exe = fs::absolute(argv0 ? argv0 : "", ec);
    if (ec || exe.empty()) return fs::current_path(ec);
    return exe.parent_path();
}

wstring LecturaArchivo::stringawstring(const string& s) {
    wstring result;
    result.reserve(s.size());
    for (size_t i = 0; i < s.size(); ) {
        unsigned char c = s[i];
        uint32_t cp;
        if (c < 0x80) { cp = c; i += 1; }
        else if (c < 0xE0) { cp = ((c & 0x1F) << 6) | (s[i + 1] & 0x3F); i += 2; }
        else if (c < 0xF0) { cp = ((c & 0x0F) << 12) | ((s[i + 1] & 0x3F) << 6) | (s[i + 2] & 0x3F); i += 3; }
        else { cp = ((c & 0x07) << 18) | ((s[i + 1] & 0x3F) << 12) | ((s[i + 2] & 0x3F) << 6) | (s[i + 3] & 0x3F); i += 4; }
        result.push_back(static_cast<wchar_t>(cp));
    }
    return result;
}


bool LecturaArchivo::leerarchivo(const fs::path& ruta, std::string& cad) {
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo.is_open()) return false;

    std::ostringstream ss;
    ss << archivo.rdbuf();
    cad = ss.str();
    return true;
}


vector<wstring> LecturaArchivo::leerTrie(const wstring& arch) {
    std::string contenido;
    vector<wstring> lista;
    if (leerarchivo(base / arch, contenido)) {
        istringstream in(contenido);
        string token;
        while (in >> token) {
            lista.push_back(stringawstring(token));
        }
    }
    return lista;
}

string LecturaArchivo::leerKMP(const wstring& arch) {
    std::string contenido;
    string res;
    if (leerarchivo(base / arch, contenido)) {
        istringstream in(contenido);
        in >> res;
    }
    return res;
}

bool LecturaArchivo::leerDijkstra(const wstring& arch, int& vertices, int& aristas,
    vector<vector<pair<int, int>>>& ady) {
    std::string contenido;
    if (leerarchivo(base / arch, contenido)) {
        if (terminaconCSV(arch)) {
            istringstream in(contenido);
            string linea;

            if (!getline(in, linea)) return false;

            struct Edge { int orig, dest, peso; bool dirigida; };
            vector<Edge> edges;

            while (getline(in, linea)) {
                if (!linea.empty() && linea.back() == '\r') linea.pop_back();
                if (linea.empty()) continue;

                vector<string> campos;
                size_t start = 0;
                for (size_t i = 0; i <= linea.size(); ++i) {
                    if (i == linea.size() || linea[i] == ',') {
                        campos.push_back(linea.substr(start, i - start));
                        start = i + 1;
                    }
                }
                if (campos.size() < 4) continue;

                try {
                    int orig = stoi(campos[0]);
                    int dest = stoi(campos[1]);
                    int peso = stoi(campos[2]);
                    string flag = campos[3];
                    while (!flag.empty() && isspace((unsigned char)flag.back())) flag.pop_back();
                    bool dirigida = (flag == "True" || flag == "true" || flag == "1");

                    edges.push_back({ orig, dest, peso, dirigida });
                }
                catch (const std::exception&) {
                    continue;
                }
            }
            std::map<int, int> idToIdx;
            auto getId = [&](int idOrig) -> int {
                auto it = idToIdx.find(idOrig);
                if (it != idToIdx.end()) return it->second;
                int nuevo = (int)idToIdx.size();
                idToIdx[idOrig] = nuevo;
                return nuevo;
                };
            for (auto& e : edges) { getId(e.orig); getId(e.dest); }

            vertices = (int)idToIdx.size();
            aristas = (int)edges.size();
            ady.assign(vertices, {});
            for (auto& e : edges) {
                int o = getId(e.orig);
                int d = getId(e.dest);
                ady[o].push_back({ d, e.peso });
                if (!e.dirigida) ady[d].push_back({ o, e.peso });
            }
            return true;
        }

        istringstream in(contenido);
        in >> vertices >> aristas;
        ady.assign(vertices, {});
        for (int i = 0; i < aristas; i++) {
            int orig, dest, peso;
            in >> orig >> dest >> peso;
            ady[orig].push_back({ dest, peso });
            ady[dest].push_back({ orig, peso });
        }
        return true;
    }

    return false;
}

bool LecturaArchivo::leerKruskal(const wstring& arch, int& vertices, vector<int>& inic, vector<int>& fin, vector<int>& nums) {
    inic.clear();
    fin.clear();
    nums.clear();
    std::string contenido;
    if (leerarchivo(base / arch, contenido)) {
        istringstream in(contenido);
        int aristas;
        in >> vertices >> aristas;
        for (int i = 0; i < aristas; i++) {
            int orig, dest, n;
            in >> orig >> dest >> n;
            if (orig >= 0 && orig < vertices && dest >= 0 && dest < vertices) {
                inic.push_back(orig);
                fin.push_back(dest);
                nums.push_back(n);
            }
        }
        return true;
    }
    return false;
}

bool LecturaArchivo::leerMochila(const wstring& arch, vector<int>& pss, vector<float>& cst) {
    pss.clear();
    cst.clear();
    std::string contenido;
    if (leerarchivo(base / arch, contenido)) {
        istringstream in(contenido);
        int p;
        float c;
        while (in >> p >> c) {
            pss.push_back(p);
            cst.push_back(c);
        }
        return true;
    }
    return false;
}

bool LecturaArchivo::leerDAG(const wstring& arch, int& vertices, vector<vector<pair<int, int>>>& ady) {
    std::string contenido;
    if (leerarchivo(base / arch, contenido)) {
        istringstream in(contenido);
        int aristas;
        in >> vertices >> aristas;
        ady.assign(vertices, {});
        for (int i = 0; i < aristas; i++) {
            int orig, dest, peso;
            in >> orig >> dest >> peso;
            if (orig >= 0 && orig < vertices && dest >= 0 && dest < vertices) {
                ady[orig].push_back({ dest, peso });  
            }
        }
        return true;
    }
    return false;
}

bool LecturaArchivo::leerFordFulkerson(const wstring& arch, int& vertices, vector<int>& cap) {
    std::string contenido;
    if (leerarchivo(base / arch, contenido)) {
        istringstream in(contenido);
        int aristas;
        in >> vertices >> aristas;
        cap.assign(vertices * vertices, 0); 
        for (int i = 0; i < aristas; i++) {
            int orig, dest, c;
            in >> orig >> dest >> c;
            if (orig >= 0 && orig < vertices && dest >= 0 && dest < vertices) {
                cap[orig * vertices + dest] += c; 
            }
        }
        return true;
    }
    return false;
}
bool LecturaArchivo::leerAgenteViajero(const wstring& arch, vector<vector<int>>& mat) {
    mat.clear();
    std::string contenido;
    if (leerarchivo(base / arch, contenido)) {
        istringstream in(contenido);
        int n;
        in >> n;
        mat.assign(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                in >> mat[i][j];
            }
        }
        return true;
    }
    return false;
}
