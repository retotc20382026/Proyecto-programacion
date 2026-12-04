"""
Convierte una descarga de OpenStreetMap (formato JSON de Overpass API) a los CSV que lee UrbanOS:
  calles.csv  Origen_ID,Destino_ID,Distancia_Metros,Es_Un_Sentido
  nodos.csv   ID,Latitud,Longitud,Nombre

Uso:  python osm_a_csv.py export.json carpeta_de_salida

Cada tramo entre dos puntos consecutivos de una calle de OSM se vuelve una arista.
La distancia se calcula con la formula de Haversine a partir de las coordenadas.
Sentido: oneway=yes/1/true -> un sentido; oneway=-1 -> un sentido al reves;
glorietas (junction=roundabout) y autopistas (highway=motorway) son de un sentido
salvo que digan oneway=no.
"""
import json, math, os, sys

def haversine(lat1, lon1, lat2, lon2):
    r = 6371000.0
    p1, p2 = math.radians(lat1), math.radians(lat2)
    dp, dl = p2 - p1, math.radians(lon2 - lon1)
    a = math.sin(dp / 2) ** 2 + math.cos(p1) * math.cos(p2) * math.sin(dl / 2) ** 2
    return 2 * r * math.asin(math.sqrt(a))

def main(entrada, salida):
    datos = json.load(open(entrada, encoding="utf-8"))
    nodos = {e["id"]: (e["lat"], e["lon"]) for e in datos["elements"] if e["type"] == "node"}
    nombre_nodo = {}
    calles = []
    for e in datos["elements"]:
        if e["type"] != "way" or "highway" not in e.get("tags", {}):
            continue
        tags = e["tags"]
        oneway = tags.get("oneway", "").lower()
        un_sentido = oneway in ("yes", "1", "true", "-1") or (
            oneway != "no" and (tags.get("junction") == "roundabout" or tags.get("highway") == "motorway"))
        puntos = [n for n in e["nodes"] if n in nodos]
        if oneway == "-1":
            puntos.reverse()
        for a, b in zip(puntos, puntos[1:]):
            d = max(1, round(haversine(*nodos[a], *nodos[b])))
            calles.append((a, b, d, un_sentido))
            for n in (a, b):
                if "name" in tags and n not in nombre_nodo:
                    nombre_nodo[n] = tags["name"].replace(",", " ")
    usados = sorted({n for a, b, _, _ in calles for n in (a, b)})
    os.makedirs(salida, exist_ok=True)
    with open(os.path.join(salida, "calles.csv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("Origen_ID,Destino_ID,Distancia_Metros,Es_Un_Sentido\n")
        for a, b, d, u in calles:
            f.write(f"{a},{b},{d},{'True' if u else 'False'}\n")
    with open(os.path.join(salida, "nodos.csv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("ID,Latitud,Longitud,Nombre\n")
        for n in usados:
            f.write(f"{n},{nodos[n][0]},{nodos[n][1]},{nombre_nodo.get(n, '')}\n")
    print(f"{len(usados)} nodos y {len(calles)} tramos de calle -> {salida}")

if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
