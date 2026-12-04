# Dataset real: calles de Toluca (OpenStreetMap)

Mapa vial de Toluca en el mismo formato CSV del profesor. Lo usan el menú (opción 3, Dijkstra) y las pruebas automáticas (`tests/pruebas.cpp`).

## Archivos

| Archivo | Contenido |
|---|---|
| `calles.csv` | 100,347 tramos de calle: `Origen_ID,Destino_ID,Distancia_Metros,Es_Un_Sentido` (2 MB) |
| `nodos.csv` | 92,040 intersecciones y puntos de calle: `ID,Latitud,Longitud,Nombre` (3.9 MB) |
| `scripts/consulta_overpass.txt` | consulta para descargar las calles en overpass-turbo.eu |
| `scripts/geojson_a_csv.py` | convierte la exportación GeoJSON de Overpass a los dos CSV |
| `scripts/osm_a_csv.py` | lo mismo, para la exportación "raw" JSON de Overpass |

## Cómo se construyó

1. Consulta de todas las calles (`highway`) dentro del recuadro 19.0, -100.0, 19.6, -99.3.
2. Exportación a GeoJSON y conversión: `python3 scripts/geojson_a_csv.py export.geojson salida 18.5 -100.5 20.5 -98.5` (los cuatro números son lat_min lon_min lat_max lon_max).
3. Cada coordenada distinta es un nodo con ID consecutivo (1, 2, 3...); dos calles que se cruzan comparten el punto, así se reconstruyen las intersecciones.
4. Distancias en metros con la fórmula de Haversine.
5. Un solo sentido: `oneway=yes`, `oneway=-1` (invertido), glorietas y autopistas. 3,727 calles son de un solo sentido.

La primera descarga traía 84 calles de Toluca, Illinois (EE. UU.); se descartaron con el recuadro de coordenadas.

## Cómo usarlo con el programa

Copiar `calles.csv` junto al ejecutable y elegir la opción 3. El lector renumera los IDs desde 0, así que se teclea **el ID menos 1**:

| Ruta | Se teclea | Resultado |
|---|---|---|
| Palacio de Gobierno (77550) → Estadio Nemesio Diez (22671) | `77549 22670` | 2338 m |
| Estadio Nemesio Diez → Palacio de Gobierno | `22670 77549` | 1684 m (otros sentidos) |
| Terminal de Autobuses (2469) → Ciudad Universitaria UAEMex (24170) | `2468 24169` | 3307 m |

Resultados verificados contra un cálculo independiente en Python. Carga del CSV: 13 a 51 ms; cada ruta, unos 55 ms con la carga incluida.
