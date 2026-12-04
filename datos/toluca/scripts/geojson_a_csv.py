"""
Convierte una exportacion GeoJSON de Overpass Turbo (calles de OpenStreetMap) a los CSV de UrbanOS:
  calles.csv  Origen_ID,Destino_ID,Distancia_Metros,Es_Un_Sentido
  nodos.csv   ID,Latitud,Longitud,Nombre

Uso:  python geojson_a_csv.py export.geojson carpeta_salida [lat_min lon_min lat_max lon_max]

El GeoJSON no incluye los IDs de los puntos, solo coordenadas. Dos calles que se cruzan comparten
exactamente el mismo punto en OpenStreetMap, asi que cada coordenada distinta se vuelve un nodo con
un ID consecutivo (1, 2, 3, ...). La caja opcional (lat/lon) descarta calles fuera de la zona;
sirve, por ejemplo, para quitar el Toluca de Illinois que la busqueda por nombre tambien trae.
"""
import json, math, os, sys

def haversine(lat1, lon1, lat2, lon2):
    r = 6371000.0
    p1, p2 = math.radians(lat1), math.radians(lat2)
    a = math.sin((p2 - p1) / 2) ** 2 + math.cos(p1) * math.cos(p2) * math.sin(math.radians(lon2 - lon1) / 2) ** 2
    return 2 * r * math.asin(math.sqrt(a))

def main(entrada, salida, caja=None):
    datos = json.load(open(entrada, encoding="utf-8"))
    id_de_punto, coords, nombre = {}, [], {}
    calles, descartadas = [], 0

    def nodo(lon, lat, nombre_calle):
        clave = (round(lat, 7), round(lon, 7))
        if clave not in id_de_punto:
            id_de_punto[clave] = len(coords) + 1
            coords.append(clave)
        i = id_de_punto[clave]
        if nombre_calle and i not in nombre:
            nombre[i] = nombre_calle.replace(",", " ")
        return i

    for f in datos["features"]:
        geom, tags = f.get("geometry") or {}, f.get("properties") or {}
        if geom.get("type") != "LineString" or "highway" not in tags:
            continue
        puntos = geom["coordinates"]
        if caja and not all(caja[0] <= lat <= caja[2] and caja[1] <= lon <= caja[3] for lon, lat in puntos):
            descartadas += 1
            continue
        oneway = str(tags.get("oneway", "")).lower()
        un_sentido = oneway in ("yes", "1", "true", "-1") or (
            oneway != "no" and (tags.get("junction") in ("roundabout", "circular") or tags.get("highway") == "motorway"))
        if oneway == "-1":
            puntos = list(reversed(puntos))
        ids = [nodo(lon, lat, tags.get("name")) for lon, lat in puntos]
        for (a, pa), (b, pb) in zip(zip(ids, puntos), zip(ids[1:], puntos[1:])):
            if a != b:
                d = max(1, round(haversine(pa[1], pa[0], pb[1], pb[0])))
                calles.append((a, b, d, un_sentido))

    os.makedirs(salida, exist_ok=True)
    with open(os.path.join(salida, "calles.csv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("Origen_ID,Destino_ID,Distancia_Metros,Es_Un_Sentido\n")
        for a, b, d, u in calles:
            f.write(f"{a},{b},{d},{'True' if u else 'False'}\n")
    with open(os.path.join(salida, "nodos.csv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("ID,Latitud,Longitud,Nombre\n")
        for i, (lat, lon) in enumerate(coords, start=1):
            f.write(f"{i},{lat},{lon},{nombre.get(i, '')}\n")
    print(f"{len(coords)} nodos y {len(calles)} tramos de calle -> {salida} ({descartadas} calles fuera de la zona)")

if __name__ == "__main__":
    caja = tuple(map(float, sys.argv[3:7])) if len(sys.argv) >= 7 else None
    main(sys.argv[1], sys.argv[2], caja)
