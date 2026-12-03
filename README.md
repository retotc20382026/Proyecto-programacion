# Proyecto UrbanOs

Prototipo educativo de consola que reúne algoritmos clásicos aplicables a problemas de planeación urbana, búsqueda de calles, rutas y asignación de recursos. Está pensado principalmente para estudiantes y personas que quieran explorar cómo se implementan estos algoritmos en C++; no es un sistema de navegación listo para producción.

> **Estado del código:** la rama `main` compila con C++17 y cuenta con pruebas automatizadas para los algoritmos principales. Las limitaciones funcionales que siguen vigentes se describen en [Limitaciones conocidas](#9-decisiones-técnicas-y-limitaciones-conocidas).

## 1. Nombre y descripción general

El programa ofrece un menú para probar distintas operaciones sobre datos pequeños: autocompletar nombres de calles, buscar texto, calcular rutas de menor costo, obtener un árbol de expansión mínima y seleccionar suministros bajo un límite de peso. La idea es mostrar soluciones algorítmicas que podrían apoyar tareas de movilidad y logística urbana.

La interacción es local y por consola. Los datos se leen de archivos de texto y los resultados se imprimen en la misma terminal.

## 2. Tecnologías, lenguajes y librerías

- **C++**, configurado como C++17 para las compilaciones x64 del proyecto.
- **Biblioteca estándar de C++:** `iostream`, `string`, `vector`, `queue`, `algorithm`, `fstream`, `sstream`, `filesystem`, entre otras.
- **Visual Studio 2022 / MSVC v143:** configuración de proyecto incluida (`.sln` y `.vcxproj`).
- No se declaran dependencias de terceros ni paquetes externos.
- **GitHub Actions** compila y ejecuta las pruebas en cada pull request hacia `main`; también se pueden lanzar manualmente desde la pestaña Actions.

## 3. Estructura de carpetas y archivos

Los fuentes están en la raíz; no hay una carpeta `src/` ni archivos de datos de ejemplo versionados.

| Archivo | Responsabilidad |
|---|---|
| `main.cpp` | Configura la locale de la consola y establece la ruta base de los archivos respecto al ejecutable; inicia el menú. |
| `Menu.h`, `Menu.cpp` | Muestra el menú, limpia la pantalla, espera ENTER y deriva las opciones a los módulos disponibles. |
| `LecturaArchivo.h`, `LecturaArchivo.cpp` | Lee archivos de texto y convierte sus contenidos a los formatos que consumen algunos algoritmos. |
| `Trie.h`, `Trie.cpp` | Construye un trie de nombres de calles y busca coincidencias por prefijo. |
| `KMP.h`, `KMP.cpp` | Implementa la búsqueda de una subcadena mediante Knuth-Morris-Pratt (KMP). |
| `Dijkstra.h`, `Dijkstra.cpp` | Calcula una ruta de costo mínimo en un grafo con pesos no negativos. |
| `DAG.h`, `DAG.cpp` | Contiene ordenamiento topológico y búsqueda de ruta de costo mínimo en un grafo acíclico dirigido. |
| `Kruskal.h`, `Kruskal.cpp` | Construye un árbol de expansión mínima ordenando aristas y uniendo componentes. |
| `FordFulkerson.h`, `FordFulkerson.cpp` | Calcula el flujo máximo en una red mediante búsqueda BFS de caminos aumentantes. |
| `Mochila.h`, `Mochila.cpp` | Resuelve una variante 0/1 de mochila con programación dinámica. |
| `AgenteViajero.h`, `AgenteViajero.cpp` | Busca un ciclo de costo mínimo para el problema del agente viajero mediante ramificación y poda. |
| `ProyectoUrbanOs.sln` | Solución de Visual Studio. |
| `ProyectoUrbanOs.vcxproj` | Configuración de compilación y lista de fuentes y encabezados. |
| `ProyectoUrbanOs.vcxproj.filters` | Organización visual de los archivos dentro de Visual Studio. |
| `.gitignore` | Excluye archivos generados y temporales de Visual Studio. |
| `.gitattributes` | Configuración de atributos de Git. |
| `tests/pruebas.cpp` | Pruebas automatizadas de los algoritmos principales. |
| `.github/workflows/tests.yml` | Workflow de GitHub Actions que compila y ejecuta las pruebas. |

### Archivos de entrada esperados

El menú busca archivos con estos nombres, en el directorio del ejecutable:

| Opción | Archivo | Formato que consume el lector actual |
|---|---|---|
| Trie | `trie.txt` | Nombres separados por espacios o saltos de línea; cada nombre es un token. |
| KMP | `kmp.txt` | El texto a buscar; el lector usa solamente el primer token. |
| Dijkstra | `dijkstra.txt` | Primera línea: `cantidad_de_vertices cantidad_de_aristas`; después, una arista por línea: `origen destino peso`. |
| DAG | `dag.txt` | Primera línea: `cantidad_de_vertices cantidad_de_aristas`; después, una arista dirigida por línea: `origen destino peso`. |
| Kruskal | `kruskal.txt` | Primera línea: `cantidad_de_vertices cantidad_de_aristas`; después, una arista por línea: `origen destino costo`. |
| Ford-Fulkerson | `fordfulkerson.txt` | Primera línea: `cantidad_de_vertices cantidad_de_aristas`; después, una arista por línea: `origen destino capacidad`. |
| Mochila | `mochila.txt` | Un objeto por línea: `peso valor`. El límite de peso se introduce por consola. |
| Agente viajero | `agenteviajero.txt` | Primera línea: cantidad de ciudades; después, una fila de la matriz de costos por ciudad. Usa `-1` para indicar que no existe una conexión. |

Estos archivos no se incluyen en el repositorio.

## 4. Arquitectura: componentes y conexiones

```text
main.cpp
  ├─ configura locale y directorio base de datos
  └─ Menu::Correr()
       ├─ muestra opciones y lee la selección
       ├─ llama al módulo elegido
       │    ├─ LecturaArchivo carga y adapta los datos (cuando existe lector)
       │    ├─ el algoritmo procesa la entrada
       │    └─ el resultado se imprime en consola
       └─ espera ENTER y vuelve al menú, o termina
```

Los módulos son clases con métodos estáticos de entrada (`Utilizar...`); no hay una capa de interfaz gráfica, servidor o base de datos. `LecturaArchivo::base` conserva la carpeta del ejecutable para resolver las rutas de los archivos. Algunos algoritmos leen los parámetros restantes directamente desde `cin` o `wcin`. El menú ofrece las opciones de los ocho módulos.

## 5. Flujo del programa e implementación

1. **Inicio:** `main` configura la locale de C++ y, en Windows, la página de códigos de la consola.
2. **Ruta de datos:** obtiene la carpeta que contiene el ejecutable y la guarda en `LecturaArchivo::base`.
3. **Menú:** `Menu::Correr` presenta las opciones en un ciclo hasta que se selecciona `0`.
4. **Selección:** cada opción llama a un módulo, que normalmente abre su archivo fijo y solicita los datos interactivos que falten.
5. **Procesamiento:** se ejecuta el algoritmo del módulo; no existe una capa común de validación de entradas.
6. **Resultado:** el módulo imprime el resultado en la terminal. El menú espera ENTER y vuelve a mostrarse.
7. **Salida:** la opción `0` termina el ciclo y devuelve el control al sistema operativo.

Algoritmos implementados o parcialmente implementados:

- **Trie:** inserta los nombres en un árbol de prefijos y recorre el subárbol correspondiente al prefijo indicado.
- **KMP:** calcula la tabla de prefijos del patrón y la reutiliza para buscar la primera coincidencia sin retroceder en el texto.
- **Dijkstra:** usa listas de adyacencia y una cola de prioridad; reconstruye la ruta mediante predecesores. El lector crea aristas en ambos sentidos, por lo que el grafo se interpreta como no dirigido.
- **DAG:** calcula grados de entrada, obtiene un orden topológico y relaja aristas en ese orden para encontrar una ruta de menor costo.
- **Kruskal:** ordena las aristas por costo y usa una estructura de conjuntos disjuntos para evitar ciclos al seleccionar conexiones.
- **Mochila:** llena una tabla de programación dinámica para elegir objetos indivisibles sin superar la capacidad, y luego imprime los índices seleccionados.
- **Ford-Fulkerson:** busca caminos aumentantes con BFS y actualiza la red residual para calcular el flujo máximo.
- **Agente viajero:** explora ciclos posibles con ramificación y poda para hallar el de menor costo.

## 6. Funciones, clases y módulos clave

- `main`: inicializa el entorno y transfiere el control al menú.
- `Menu::Correr`: controla el ciclo principal y despacha las opciones.
- `LecturaArchivo::leerTrie`, `leerKMP`, `leerDijkstra`, `leerDAG`, `leerKruskal`, `leerFordFulkerson`, `leerMochila`, `leerAgenteViajero`: transforman archivos de texto en tokens, grafos, matrices o listas de objetos.
- `Trie::UtilizarTrie`: carga calles, recibe un prefijo y muestra las coincidencias encontradas.
- `KMP::metodopi` y `KMP::buscarKMP`: preparan la tabla de prefijos y buscan el patrón.
- `Dijkstra::dijkstramtd`: calcula distancias y predecesores; `UtilizarDijkstra` muestra la ruta.
- `DAG::ordenTopologico` y `DAG::mtddag`: validan aciclicidad y calculan la ruta de costo mínimo en el orden topológico.
- `Kruskal::encontrar`, `Kruskal::unir` y `Kruskal::mtdkruskal`: administran componentes y eligen las aristas del árbol mínimo.
- `Mochila::mtdmochila`: calcula el valor máximo alcanzable y reconstruye los objetos seleccionados.
- `AgenteViajero::hacertsp`: explora recursivamente rutas candidatas y poda las que no pueden mejorar el costo encontrado.

## 7. Instalación y ejecución

### Entorno previsto

El proyecto está preparado para **Windows y Visual Studio 2022**, con la carga de trabajo **Desarrollo para el escritorio con C++** y el toolset **MSVC v143**. Las configuraciones x64 indican C++17.

1. Clona el repositorio:

   ```bash
   git clone https://github.com/retotc20382026/Proyecto-programacion.git
   cd Proyecto-programacion
   ```

2. Abre `ProyectoUrbanOs.sln` en Visual Studio.
3. Selecciona la configuración `Debug` o `Release` y la plataforma `x64`.
4. Compila la solución y ejecuta el programa desde Visual Studio.
5. Coloca junto al ejecutable los archivos de datos que vaya a usar la opción elegida.

En Linux con `g++`, también se puede compilar y ejecutar desde la raíz del repositorio:

```bash
g++ -std=c++17 AgenteViajero.cpp DAG.cpp Dijkstra.cpp FordFulkerson.cpp \
  KMP.cpp Kruskal.cpp LecturaArchivo.cpp Menu.cpp Mochila.cpp Trie.cpp main.cpp \
  -o ProyectoUrbanOs
./ProyectoUrbanOs
```

Para compilar y ejecutar las pruebas automatizadas:

```bash
g++ -std=c++17 -Wall -o pruebas tests/pruebas.cpp \
  LecturaArchivo.cpp Trie.cpp KMP.cpp Dijkstra.cpp Kruskal.cpp Mochila.cpp \
  DAG.cpp FordFulkerson.cpp AgenteViajero.cpp
./pruebas
```

## 8. Ejemplo de uso

Ejemplo para Dijkstra. Crea `dijkstra.txt` junto al ejecutable con este grafo:

```text
4 4
0 1 4
0 2 1
2 1 2
1 3 1
```

Al seleccionar `3` en el menú, el programa espera el vértice de inicio y el de destino. Introduce:

```text
0 3
```

La salida esperada del algoritmo es:

```text
Ruta: 0 -> 2 -> 1 -> 3
Costo total: 4
```

El costo se calcula como `1 + 2 + 1`.

## 9. Decisiones técnicas y limitaciones conocidas

### Decisiones visibles en el código

- La aplicación es una **consola** y los algoritmos están separados por módulo.
- Los datos se guardan en **archivos de texto sencillos**, no en una base de datos.
- La ruta base se deriva de la ubicación del ejecutable para que el programa encuentre los archivos aunque se inicie desde otro directorio.
- La mayoría de las operaciones usa estructuras de la biblioteca estándar, como vectores, colas de prioridad y flujos de texto.

### Limitaciones conocidas

- **No se validan sistemáticamente** los archivos, cantidades de vértices, índices, pesos ni todas las entradas interactivas. Un archivo mal formado puede producir resultados incorrectos o accesos fuera de rango.
- **Dijkstra requiere pesos no negativos** y el lector actual convierte cada arista en una conexión bidireccional.
- **KMP procesa un solo token** tanto del archivo como del patrón; no admite frases con espacios y reporta el índice desde cero.
- **Trie también tokeniza por espacios** y su conjunto de caracteres admitido es limitado; los nombres fuera de él no se insertan correctamente.
- **El agente viajero limita la búsqueda a 30 ciudades** y su costo puede crecer exponencialmente con el tamaño de la matriz.
- **No se incluyen archivos de datos de ejemplo**, así que hay que crearlos con los formatos indicados antes de usar las opciones del menú.

## 10. Posibles mejoras futuras

1. Añadir archivos de ejemplo para cada algoritmo y documentar formalmente sus formatos.
2. Validar entradas y reportar errores claros cuando falten archivos o haya datos inválidos.
3. Permitir frases completas, normalizar mayúsculas/minúsculas y ampliar el soporte Unicode en las búsquedas.
4. Reemplazar arreglos manuales y memoria dinámica por contenedores y tipos seguros de la biblioteca estándar cuando corresponda.
5. Ampliar las pruebas automatizadas para cubrir más casos límite y formatos de archivos.
6. Separar datos, lógica y presentación para facilitar mantenimiento y reutilización.
7. Añadir pruebas automatizadas para resultados, casos límite y formatos de archivos; configurar un workflow de CI que compile y ejecute esas pruebas.
