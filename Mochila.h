#include <string>
class Mochila
{
private:
	struct Objeto;
	static void mtdmochila(const Objeto* objs, int n, int lim);
public:
	static void UtilizarMochila(const std::wstring& arch);
};

