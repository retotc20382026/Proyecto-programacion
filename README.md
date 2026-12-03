# Proyecto UrbanOs

Prototipo educativo de consola que reúne algoritmos clásicos aplicables a problemas de planeación urbana, búsqueda de calles, rutas y asignación de recursos. Está pensado principalmente para estudiantes y personas que quieran explorar cómo se implementan estos algoritmos en C++; no es un sistema de navegación listo para producción.

> **Estado del código:** esta documentación describe los archivos de la rama `master`. La revisión actual contiene funciones sin implementar y errores de compilación conocidos; consulta [Limitaciones conocidas](#9-decisiones-técnicas-y-limitaciones-conocidas) antes de intentar ejecutarlo.

## 1. Nombre y descripción general

El programa ofrece un menú para probar distintas operaciones sobre datos pequeños: autocompletar nombres de calles, buscar texto, calcular rutas de menor costo, obtener un árbol de expansión mínima y seleccionar suministros bajo un límite de peso. La idea es mostrar soluciones algorítmicas que podrían apoyar tareas de movilidad y logística urbana.

La interacción es local y por consola. Los datos se leen de archivos de texto y los resultados se imprimen en la misma terminal.

## 2. Tecnologías, lenguajes y librerías

- **C++**, configurado como C++17 para las compilaciones x64 del proyecto.
- **Biblioteca estándar de C++:** `iostream`, `string`, `vector`, `queue`, `algorithm`, `fstream`, `sstream`, `filesystem`, entre otras.
- **Visual Studio 2022 / MSVC v143:** configuración de proyecto incluida (`.sln` y `.vcxproj`).
- No se declaran dependencias de terceros ni paquetes externos.
- GitHub Actions tiene un archivo en `.github/workflows/tests.yml`, pero actualmente solo contiene texto y no define trabajos ni pruebas ejecutables.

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
| `DAG.h`, `DAG.cpp` | Contiene ordenamiento topológico y búsqueda de ruta de costo mínimo en un grafo acíclico dirigido. No está conectado al menú. |
| `Kruskal.h`, `Kruskal.cpp` | Construye un árbol de expansión mínima ordenando aristas y uniendo componentes. |
| `FordFulkerson.h`, `FordFulkerson.cpp` | Declara una interfaz para flujo máximo; la implementación está pendiente. |
| `Mochila.h`, `Mochila.cpp` | Resuelve una variante 0/1 de mochila con programación dinámica. |
| `AgenteViajero.h`, `AgenteViajero.cpp` | Esboza una búsqueda con poda para el problema del agente viajero; está incompleta. |
| `ProyectoUrbanOs.sln` | Solución de Visual Studio. |
| `ProyectoUrbanOs.vcxproj` | Configuración de compilación y lista de fuentes y encabezados. |
| `ProyectoUrbanOs.vcxproj.filters` | Organización visual de los archivos dentro de Visual Studio. |
| `.gitignore` | Excluye archivos generados y temporales de Visual Studio. |
| `.gitattributes` | Configuración de atributos de Git. |
| `.github/workflows/tests.yml` | Archivo que parece destinado a GitHub Actions, pero no define un workflow válido. |

### Archivos de entrada esperados

El menú busca archivos con estos nombres, en el directorio del ejecutable:

| Opción | Archivo | Formato que consume el lector actual |
|---|---|---|
| Trie | `trie.txt` | Nombres separados por espacios o saltos de línea; cada nombre es un token. |
| KMP | `kmp.txt` | El texto a buscar; el lector usa solamente el primer token. |
| Dijkstra | `dijkstra.txt` | Primera línea: `cantidad_de_vertices cantidad_de_aristas`; después, una arista por línea: `origen destino peso`. |
| Kruskal | `kruskal.txt` | Una arista por línea: `letra_origen letra_destino costo`. |
| Mochila | `mochila.txt` | Un objeto por línea: `peso valor`. El límite de peso se introduce por consola. |
| Agente viajero | `agenteviajero.txt` | El lector está declarado, pero no implementado; no hay un formato operativo. |

Estos archivos no se incluyen en el repositorio. La opción de DAG no tiene un archivo de entrada operativo desde el menú.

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

Los módulos son clases con métodos estáticos de entrada (`Utilizar...`); no hay una capa de interfaz gráfica, servidor o base de datos. `LecturaArchivo::base` conserva la carpeta del ejecutable para resolver las rutas de los archivos. Algunos algoritmos leen los parámetros restantes directamente desde `cin` o `wcin`.

La conexión del menú no está completa: aunque el menú muestra DAG y Ford-Fulkerson, sus opciones no llaman a esos algoritmos. La opción del agente viajero sí intenta llamar a su módulo, pero este todavía no funciona.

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
- **DAG:** calcula grados de entrada, obtiene un orden topológico y relaja aristas en ese orden para encontrar una ruta de menor costo. El código del algoritmo existe, pero no se integra con el menú y su interfaz/lector tienen errores pendientes.
- **Kruskal:** ordena las aristas por costo y usa una estructura de conjuntos disjuntos para evitar ciclos al seleccionar conexiones.
- **Mochila:** llena una tabla de programación dinámica para elegir objetos indivisibles sin superar la capacidad, y luego imprime los índices seleccionados.
- **Agente viajero y Ford-Fulkerson:** solo están esbozados o declarados; no ofrecen un flujo completo de trabajo.

## 6. Funciones, clases y módulos clave

- `main`: inicializa el entorno y transfiere el control al menú.
- `Menu::Correr`: controla el ciclo principal y despacha las opciones.
- `LecturaArchivo::leerTrie`, `leerKMP`, `leerDijkstra`, `leerKruskal`, `leerMochila`: transforman archivos de texto en tokens, grafos o listas de objetos.
- `Trie::UtilizarTrie`: carga calles, recibe un prefijo y muestra las coincidencias encontradas.
- `KMP::metodopi` y `KMP::buscarKMP`: preparan la tabla de prefijos y buscan el patrón.
- `Dijkstra::dijkstramtd`: calcula distancias y predecesores; `UtilizarDijkstra` muestra la ruta.
- `DAG::ordenTopologico` y `DAG::mtddag`: validan aciclicidad y calculan la ruta de costo mínimo en el orden topológico.
- `Kruskal::encontrar`, `Kruskal::unir` y `Kruskal::mtdkruskal`: administran componentes y eligen las aristas del árbol mínimo.
- `Mochila::mtdmochila`: calcula el valor máximo alcanzable y reconstruye los objetos seleccionados.
- `AgenteViajero::hacertsp`: contiene parte de una búsqueda recursiva con poda, pero no una implementación compilable y completa.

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

**Importante:** en el estado actual de `master`, se esperan errores de compilación descritos abajo. Por ello, estos pasos describen el entorno y el procedimiento previsto, pero no garantizan que se genere un ejecutable sin corregir primero el código.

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

El costo se calcula como `1 + 2 + 1`. Este ejemplo describe el comportamiento previsto del módulo cuando el proyecto pueda compilarse; no implica que la revisión actual esté lista para ejecutarse.

## 9. Decisiones técnicas y limitaciones conocidas

### Decisiones visibles en el código

- La aplicación es una **consola** y los algoritmos están separados por módulo.
- Los datos se guardan en **archivos de texto sencillos**, no en una base de datos.
- La ruta base se deriva de la ubicación del ejecutable para que el programa encuentre los archivos aunque se inicie desde otro directorio.
- La mayoría de las operaciones usa estructuras de la biblioteca estándar, como vectores, colas de prioridad y flujos de texto.

### Limitaciones de esta revisión

- **No compila tal como está:** `DAG.h` contiene una declaración mal formada (`vector<int>$ orden`); `FordFulkerson.h` termina con una llave de cierre sobrante; y `AgenteViajero.cpp` no coincide con la firma declarada y llama a `tsp`, que no está definido.
- **DAG incompleto como funcionalidad:** `Menu.cpp` no invoca `DAG::UtilizarDAG`, y `LecturaArchivo` no declara ni implementa `leerDAG`, aunque `DAG.cpp` intenta usarlo.
- **Ford-Fulkerson no implementado:** el `.cpp` solo incluye su encabezado y la opción del menú es un comentario pendiente.
- **Agente viajero incompleto:** el lector de su matriz está vacío y `UtilizarAgenteViajero` no tiene lógica de ejecución.
- **No se validan sistemáticamente** los archivos, cantidades de vértices, índices, pesos ni todas las entradas interactivas. Un archivo mal formado puede producir resultados incorrectos o accesos fuera de rango.
- **Dijkstra requiere pesos no negativos** y el lector actual convierte cada arista en una conexión bidireccional.
- **KMP procesa un solo token** tanto del archivo como del patrón; no admite frases con espacios y reporta el índice desde cero.
- **Trie también tokeniza por espacios** y su conjunto de caracteres admitido es limitado; los nombres fuera de él no se insertan correctamente.
- **Kruskal inicializa los conjuntos para letras minúsculas `a`–`z`**, por lo que otros identificadores no están soportados de forma segura.
- **No hay archivos de datos ni pruebas automatizadas** en el repositorio. El archivo de GitHub Actions no define un workflow ejecutable.

## 10. Posibles mejoras futuras

1. Corregir los errores de compilación y completar los lectores y módulos pendientes.
2. Conectar DAG y Ford-Fulkerson al menú, y terminar el flujo del agente viajero.
3. Añadir archivos de ejemplo para cada algoritmo y documentar formalmente sus formatos.
4. Validar entradas y reportar errores claros cuando falten archivos o haya datos inválidos.
5. Permitir frases completas, normalizar mayúsculas/minúsculas y ampliar el soporte Unicode en las búsquedas.
6. Reemplazar arreglos manuales y memoria dinámica por contenedores y tipos seguros de la biblioteca estándar cuando corresponda.
7. Añadir pruebas automatizadas para resultados, casos límite y formatos de archivos; configurar un workflow de CI que compile y ejecute esas pruebas.
8. Separar datos, lógica y presentación para facilitar mantenimiento y reutilización.
