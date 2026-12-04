# UrbanOS - Documentación de QA

Dec 3, 2026 - Germán, Iker, Ileana, Santiago

## 1. Resumen del estado de calidad

Corte de revisión final: **3 de diciembre de 2026, después de la exposición**, rama `master` antes del cierre en el commit `e578824` (incluye el lector CSV de German y sus ajustes de mensajes). Por decisión del equipo ya no se modifica la lógica de los algoritmos; lo que se sube en el cierre son las pruebas, el workflow, el dataset y esta documentación. Todo lo que aparece aquí se compiló y se ejecutó; ningún resultado viene de leer el código nada más.

**Cierre (3 dic, 18:41):** el equipo subió a `master` el commit `0119120` "QA: pruebas finales (60), workflow y dataset de Toluca". Se verificó que `tests.yml`, `tests/pruebas.cpp`, `datos/toluca/calles.csv` y `datos/toluca/nodos.csv` son idénticos byte por byte a los preparados por QA, que `pruebas.cpp` ya no está en la raíz y que una copia limpia de `master` compila y da **60 de 60** con código de salida 0. Este documento se agrega después como `docs/QA.md`.

**En una línea:** los 8 algoritmos dan resultados correctos con los datos del equipo, con los del profesor y con un mapa real de Toluca; las 60 pruebas automatizadas pasan sobre `master`, y el cierre consiste en integrar (pruebas en su carpeta, workflow en `main`), no en cambiar lógica.

| Algoritmo | Opción del menú | Estado | Evidencia principal |
| --- | --- | --- | --- |
| Trie | 1 | Funciona | 7 pruebas; en Linux falla la búsqueda por prefijo desde el menú (ver D8) |
| KMP | 2 | Funciona | 8 pruebas; texto de 1 millón de caracteres en menos de 0.03 s |
| Dijkstra | 3 | Funciona, ya lee `calles.csv` | 6 pruebas; resultados idénticos a una referencia en Python con el mapa de Toluca |
| DAG | 4 | Funciona | 6 pruebas; detecta ciclos y acepta pesos negativos |
| Kruskal | 5 | Funciona (solo `.txt`) | 8 pruebas; 11,550 m con los datos del profesor |
| Ford-Fulkerson | 6 | Funciona | 4 pruebas; flujo máximo verificado a mano |
| Mochila 0/1 | 7 | Funciona | 5 pruebas; incluye capacidad 0 y objetos que no caben |
| Agente viajero | 8 | Funciona | 4 pruebas; límite de 30 ciudades, reporta ramas podadas |

Cifras clave para la presentación:

- **60 de 60** pruebas pasan sobre `master` (`e578824`): 48 de algoritmos, 9 del lector CSV con los datos del profesor y 3 con el mapa real de Toluca.
- Mapa real de Toluca: **92,040 nodos** y **100,347 segmentos de calle**, cargados en **13 a 51 ms**.
- Ruta Palacio de Gobierno → Estadio Nemesio Diez en ese mapa: **2,338 m**, calculada en unos 55 ms incluyendo la carga del archivo.
- Las 60 pruebas completas, incluidas tres búsquedas sobre el mapa de Toluca, corren en menos de 0.6 s.

## 2. Estrategia de pruebas

Se probó en cinco niveles, de lo más pequeño a lo más cercano al uso real:

1. **Verificación manual con los datos del equipo.** Cada `.txt` del equipo (trie, kmp, dijkstra, dag, kruskal, fordfulkerson, mochila, agenteviajero) se corrió en el programa y el resultado se comparó contra un cálculo a mano o contra una implementación de referencia en Python.
2. **Pruebas unitarias automatizadas** (`tests/pruebas.cpp`). Cubren el caso normal y los casos borde de cada algoritmo: archivo vacío, archivo inexistente, nodo fuera de rango, grafo desconectado, ciclo en el DAG, capacidad 0 en la mochila, una sola ciudad en el agente viajero, etc.
3. **Integración continua.** Un workflow de GitHub Actions compila y corre esas pruebas cada vez que se abre o actualiza un Pull Request hacia `main`.
4. **Datos reales y escala.** El dataset de muestra del profesor, el mapa de Toluca extraído de OpenStreetMap y ciudades sintéticas de hasta 490 mil nodos, midiendo tiempos de carga y de consulta.
5. **Prueba de mutación.** Se rompió a propósito una línea de Kruskal para confirmar que las pruebas lo detectan: el programa de pruebas terminó con código 1 (falla) en lugar de 0. Así se demuestra que las pruebas no pasan "por accidente".

**Ambiente:** Ubuntu (WSL) con `g++ -std=c++17 -Wall` para las pruebas, `ubuntu-latest` en GitHub Actions y Visual Studio 2022 en las máquinas del equipo. Los resultados de lógica coinciden en los tres; las diferencias de consola (acentos, lectura de texto) solo aparecen en Linux y están en el registro de defectos.

**Criterio de aceptación:** un algoritmo se considera listo cuando (a) da el mismo resultado que la referencia, (b) pasa todas sus pruebas, incluidos los bordes, y (c) no rompe la compilación del resto del programa.

## 3. Pruebas unitarias (`tests/pruebas.cpp`)

**Qué es:** un programa de C++ aparte del menú, sin librerías externas, que llama a cada algoritmo como lo haría el usuario y revisa que la salida diga lo que debe decir. Si una sola prueba falla, el programa termina con código 1 y GitHub Actions marca el Pull Request en rojo.

**Cómo funciona por dentro:**

- `escribirArchivo` crea los archivos de datos de cada prueba en una carpeta temporal del sistema (`pruebas_proyecto`), así las pruebas no dependen de los `.txt` del equipo ni los modifican.
- `ejecutar(funcion, entrada)` simula lo que el usuario teclea (por ejemplo `"0 5"` para origen y destino) y captura lo que el algoritmo imprime.
- `revisar(nombre, salida, texto, debeAparecer)` comprueba que un texto aparezca (o que no aparezca) en esa salida e imprime `[ OK ]` o `[FALLA]`.

**Cobertura por algoritmo** (versión final):

| Algoritmo | Pruebas | Qué cubren |
| --- | --- | --- |
| Trie | 7 | prefijo con varias coincidencias, sin coincidencias, Ñ y saltos de Windows, datos del equipo |
| KMP | 8 | patrón al inicio, al final, varias apariciones, patrón ausente, patrón más largo que el texto |
| Dijkstra (.txt) | 6 | ruta mínima, nodo inalcanzable, datos del equipo |
| Kruskal | 8 | costo total, aristas elegidas, empates, grafo desconectado (aviso de bosque) |
| Mochila | 5 | óptimo conocido, capacidad 0, ningún objeto cabe |
| DAG | 6 | orden topológico, pesos negativos, detección de ciclo, nodo fuera de rango |
| Ford-Fulkerson | 4 | flujo máximo conocido, fuente sin salida |
| Agente viajero | 4 | recorrido óptimo, ciudades sin conexión (-1), una sola ciudad |
| Lectura CSV | 9 | datos del profesor (2,250 m de ida y 3,150 m de regreso), calle de un sentido, nodo fuera de rango, saltos de Windows, línea mal formada |
| Dataset Toluca | 3 | tres rutas reales verificadas contra Python (2,338, 1,684 y 3,307 m); se omiten si no existe `datos/toluca/calles.csv` |
| **Total** | **60** |  |

**Resultado final sobre `master` (`e578824`):** 60 de 60 pasan, código de salida 0. Hay advertencias `-Wsign-compare` en Trie y KMP (comparar `int` con el tamaño de un `string`); no afectan el resultado.

**Prueba de mutación del lector CSV:** se cambió `LecturaArchivo.cpp` para que agregara siempre la calle de regreso, como si no existieran los sentidos únicos. Fallaron 6 pruebas (las de regreso del profesor, la de un solo sentido y las tres de Toluca) y el programa terminó con código 1. Después se restauró el archivo. Esto demuestra que las pruebas nuevas sí detectan si alguien rompe los sentidos únicos.

## 4. Integración continua (GitHub Actions)

**Para qué sirve:** cada vez que alguien abre o actualiza un Pull Request hacia `main`, GitHub compila el proyecto en una máquina Ubuntu limpia y corre las pruebas. Si algo se rompe, el PR aparece en rojo antes de mezclarse. También se puede lanzar a mano desde la pestaña Actions (`workflow_dispatch`).

Archivo `.github/workflows/tests.yml` propuesto:

```yaml
name: Pruebas unitarias
on:
  push:
    branches: [ master ]
  pull_request:
    branches: [ master ]
  workflow_dispatch:
jobs:
  pruebas:
    runs-on: ubuntu-latest
    steps:
      - name: Descargar el codigo
        uses: actions/checkout@v4
      - name: Compilar las pruebas
        run: |
          g++ -std=c++17 -Wall -o pruebas tests/pruebas.cpp \
            LecturaArchivo.cpp Trie.cpp KMP.cpp Dijkstra.cpp Kruskal.cpp Mochila.cpp \
            DAG.cpp FordFulkerson.cpp AgenteViajero.cpp
      - name: Ejecutar las pruebas
        run: ./pruebas
```

**Estado en el repositorio (3 dic):**

| Rama | Antes del cierre | Después del cierre |
| --- | --- | --- |
| `master` (rama de entrega) | `tests.yml` viejo: solo PR hacia `main` y compilaba 5 algoritmos; `pruebas.cpp` en la raíz | `tests.yml` que corre con cada push y PR hacia `master`, compila los 8 algoritmos y ejecuta `tests/pruebas.cpp` con 60 pruebas |
| `main` | solo `README.md` (commit `595d031`) | se queda así por decisión del equipo |

**Por qué el workflow corre sobre `master`:** el equipo decidió que la entrega vive en `master` y que `main` solo conserva el README. El workflow original solo se disparaba con PR hacia `main`, así que nunca habría corrido. Además se simuló mezclar `master` → `main`: da 9 conflictos y perdería archivos como `main.cpp` y `Kruskal.cpp`, por lo que no se debe hacer.

**Evidencia:** commit `0119120` en `master` (3 dic, 18:41). El workflow se dispara con ese push y la corrida queda en la pestaña Actions del repo como "Pruebas unitarias". De forma independiente, QA descargó `master` tal como quedó, ejecutó exactamente los comandos del workflow y obtuvo `60 de 60 pruebas pasaron` con código de salida 0.

## 5. Datasets utilizados

| Dataset | Origen | Tamaño | Para qué se usó |
| --- | --- | --- | --- |
| Archivos `.txt` del equipo | escritos por el equipo | 5 a 20 líneas cada uno | probar que cada opción del menú funciona; son datos de prueba, no datos reales |
| Muestra del profesor (`urban_data_sample`) | profesor | 11 nodos, 22 calles (`calles.csv`, `nodos.csv`) | validar el formato CSV oficial y los resultados contra una referencia |
| Toluca (OpenStreetMap) | consulta Overpass, exportada en GeoJSON | 92,040 nodos, 100,347 segmentos; `calles.csv` 2 MB, `nodos.csv` 3.9 MB | demostrar el algoritmo con un mapa real masivo |
| Ciudades sintéticas | script `generar.py` | 10 mil, 90 mil y 490 mil nodos (hasta 31 MB) | medir cómo crece el tiempo con el tamaño |

**Cómo se construyó el dataset de Toluca:**

1. Consulta en Overpass Turbo de todas las calles (`highway`) dentro del recuadro 19.0, -100.0, 19.6, -99.3.
2. Exportación a GeoJSON y conversión con `geojson_a_csv.py` al mismo formato del profesor: `Origen_ID,Destino_ID,Distancia_Metros,Es_Un_Sentido`.
3. La distancia de cada segmento se calcula con la fórmula de Haversine (distancia sobre la esfera terrestre) a partir de las coordenadas.
4. Se respetan los sentidos únicos de OSM: `oneway=yes`, `oneway=-1` (sentido invertido), glorietas y autopistas. Resultado: 3,727 calles de un solo sentido.
5. Los IDs de OSM (números de hasta 11 dígitos) se renumeran del 1 en adelante para que quepan en un `int`.

**Hallazgo de calidad en los datos:** la primera exportación traía 84 calles de **Toluca, Illinois (EE. UU.)**, porque la búsqueda por nombre encontró las dos ciudades. Se corrigió filtrando por coordenadas; quedaron 23,829 calles, todas de México. Es un buen ejemplo de por qué hay que revisar los datos y no solo el código.

## 6. Ingesta CSV y escalamiento

**La regla nueva:** el programa debe leer archivos `.csv`/`.json` en milisegundos y trabajar con un dataset oficial masivo.

**Qué hay en `master` (commit `4e4e316`, German):** `LecturaArchivo::leerDijkstra` detecta si el archivo termina en `.csv`; si sí, salta el encabezado, lee `Origen_ID,Destino_ID,Distancia_Metros,Es_Un_Sentido`, ignora líneas mal formadas y finales `\r` de Windows, renumera los IDs en orden de aparición y agrega la arista de regreso solo si la calle **no** es de un sentido. La opción 3 del menú ahora abre `calles.csv`. Kruskal sigue leyendo `kruskal.txt`.

**Verificación del lector de `master`** (C++ contra una referencia en Python que hace el mismo cálculo desde cero):

| Datos | Ruta | Referencia | Programa |
| --- | --- | --- | --- |
| Profesor | ID 1 → ID 6 | 2,100 m | 2,100 m |
| Profesor | Estadio (5) → Palacio (1) | 3,150 m | 3,150 m |
| Toluca | Palacio de Gobierno → Estadio | 2,338 m | 2,338 m |
| Toluca | Estadio → Palacio de Gobierno | 1,684 m | 1,684 m |
| Toluca | Terminal → Ciudad Universitaria | 3,307 m | 3,307 m |

Que ida y regreso den distinto (2,338 vs 1,684 m) es correcto: confirma que el programa respeta los sentidos únicos. El lector `.txt` anterior daba 2,250 m en Estadio → Palacio con los datos del profesor porque trataba todas las calles como de doble sentido.

**Tiempos medidos** (carga del archivo / cálculo de la ruta; sin optimizar `-O0` / optimizado `-O2`):

| Tamaño del mapa | Carga | Consulta |
| --- | --- | --- |
| 10 mil nodos / 19,800 calles | 10 / 2 ms | 15 / 3 ms |
| 90 mil / 179,400 | 102 / 22 ms | 146 / 35 ms |
| 490 mil / 978,600 (31 MB) | 505 / 190 ms | 903 / 260 ms |
| **Toluca real:** 92,040 / 100,347 | **51 / 13 ms** | unos 55 ms con carga incluida |

El tiempo crece casi en proporción al tamaño, como se espera de Dijkstra con montículo (O((V + E) log V)). Kruskal sobre Toluca (con el lector CSV propuesto) suma 2,798,128 m en 71 ms y avisa que el mapa forma un bosque de 25 componentes, es decir, zonas sin calle que las conecte con el resto.

**Fuera de alcance por ahora:** Voronoi con datos del INEGI, Manacher y los datos de tráfico de Kaggle no están implementados ni probados.

## 7. Registro de defectos

Severidad: **Alta** = da un resultado incorrecto o impide usar la opción; **Media** = el resultado es correcto pero es fácil usarlo mal; **Baja** = estético, de entorno o documentación.

| ID | Defecto | Severidad | Estado |
| --- | --- | --- | --- |
| D1 | `Mochila.cpp` usaba la variable `tmñ` (ñ en código) y codificación mixta; no compilaba en Linux | Alta | Corregido (`tam`, UTF-8) |
| D2 | Kruskal guardaba los nodos como `char`; fallaba con nodos de 2 dígitos (2 pruebas en rojo) | Alta | Corregido (nodos numéricos) |
| D3 | DAG y Ford-Fulkerson no estaban conectados en el menú | Alta | Corregido (8 de 8 opciones) |
| D4 | El lector `.txt` de Dijkstra ignora calles de un sentido (2,250 m en vez de 3,150 m) | Alta | Corregido: la opción 3 usa `calles.csv`; cubierto por pruebas |
| D5 | Dijkstra CSV pide y muestra el número interno del nodo, no el ID de `nodos.csv` (el interno es el ID menos 1) | Media | Mitigado: el programa ahora dice "índice basado en 0"; se deja así por decisión del equipo |
| D6 | Si un ID del CSV no cabe en `int` (IDs crudos de OSM), la línea se descarta sin aviso | Media | Aceptado; el dataset de Toluca ya viene renumerado |
| D7 | Kruskal no lee CSV; usa `kruskal.txt` | Media | Aceptado (fuera de alcance) |
| D8 | En Linux la búsqueda por prefijo del Trie falla desde el menú por mezclar `cin` y `wcin` | Baja | Aceptado; en Windows/Visual Studio funciona |
| D9 | `KMP.cpp` está en Latin-1; los acentos salen mal en Linux | Baja | Aceptado |
| D10 | El Trie separa por espacios, así que "Paseo Tollocan" se guarda como dos palabras | Baja | Aceptado (decisión de diseño) |
| D11 | `pruebas.cpp` estaba en la raíz y el `tests.yml` de `master` era el viejo | Alta para CI | Corregido en el cierre |
| D12 | El dataset trajo 84 calles de Toluca, Illinois | Alta para los datos | Corregido con recuadro de coordenadas |
| D13 | README y sitio web dicen 5 de 8 algoritmos y "CI pendiente" | Baja | Pendiente del equipo |
| D14 | Advertencias `-Wsign-compare` en Trie y KMP | Baja | Aceptado, sin efecto en resultados |
| D15 | Dijkstra con un nodo fuera de rango podía leer memoria inválida | Alta | Corregido por German (`e578824`): ahora responde "No hay ruta"; cubierto por prueba |
| D16 | main borró todo el código (commit 595d031); mezclar master hacia main da 9 conflictos y perdería archivos sin cambios como main.cpp y Kruskal.cpp | Alta para la entrega | Cerrado por decisión del equipo: la entrega vive en master y main conserva solo el README |

## 8. Pendientes y riesgos

**Antes de la entrega:**

- [x] Reescribir las pruebas de CSV para el lector de German (9 pruebas + 3 de Toluca, 60 de 60).
- [x] Subir `tests/pruebas.cpp`, el `tests.yml` completo, `datos/` y `docs/QA.md`; borrar `pruebas.cpp` de la raíz.
- [x] Hacer push directo a `master` (nunca mezclar hacia `main`, por D16) y guardar captura de Actions en verde.
- [x] D5 y D7: el equipo decidió no tocar la lógica; quedan documentados.
- [ ] Actualizar README y sitio web.

**Riesgos:**

| Riesgo | Impacto | Qué hacer |
| --- | --- | --- |
| Cambios de último momento a los algoritmos sin correr las pruebas | Se rompe algo que ya funcionaba | Mezclar a `master` solo por PR, con Actions en verde |
| La demo en vivo se hace en Linux | Trie y acentos de KMP se ven mal (D8, D9) | Hacer la demo en Visual Studio/Windows |
| En la demo se teclea el ID de `nodos.csv` | La ruta sale de otro nodo (D5) | Restar 1 al ID (el programa ya lo indica) |
| Preguntas sobre Voronoi, Manacher o Kaggle | No hay evidencia | Decir con claridad que quedaron fuera de alcance |

## 9. Cómo reproducir las pruebas

En Ubuntu o WSL, desde la raíz del repositorio (con `pruebas.cpp` dentro de `tests/`):

```bash
g++ -std=c++17 -Wall -o pruebas tests/pruebas.cpp \
  LecturaArchivo.cpp Trie.cpp KMP.cpp Dijkstra.cpp Kruskal.cpp Mochila.cpp \
  DAG.cpp FordFulkerson.cpp AgenteViajero.cpp
./pruebas
echo $?   # 0 = todas pasaron, 1 = al menos una falló
```

La última línea de la salida dice cuántas pasaron: `60 de 60 pruebas pasaron`. Las 3 pruebas de Toluca buscan `datos/toluca/calles.csv` desde la carpeta donde se ejecuta, así que hay que correr `./pruebas` desde la raíz del repositorio.

**Ruta con el mapa de Toluca:**

1. Compilar el programa completo (`main.cpp` y todos los `.cpp`) y copiar `calles.csv` de `datos/toluca/` junto al ejecutable.
2. Elegir la opción 3 (Dijkstra) y teclear `77549 22670`: son Palacio de Gobierno (ID 77550) y Estadio (ID 22671) menos 1, por D5.
3. Debe imprimir `Costo total: 2338`.

**Regenerar el dataset desde cero:** pegar `consulta_overpass.txt` en overpass-turbo.eu, exportar como GeoJSON y correr `python3 geojson_a_csv.py export.geojson`. Salen `calles.csv` y `nodos.csv`.

**Prueba de mutación:** cambiar en `Kruskal.cpp` la comparación del ordenamiento (por ejemplo `<` por `>`), compilar y correr `./pruebas`: deben aparecer líneas `[FALLA]` y `echo $?` debe dar 1. Después se deshace el cambio.
