#!/usr/bin/env python3
"""
descargar_muestras.py

Descarga desde freesound.org las muestras de audio listadas en muestras.json
y las guarda con el nombre que necesita el DFPlayer Mini:

    tarjeta_sd/mp3/0001.mp3, tarjeta_sd/mp3/0002.mp3, ...

Usa la "vista previa" en MP3 de alta calidad (128 kbps) que Freesound publica
para cada sonido. Esa versión se puede descargar sin cuenta y el DFPlayer la
reproduce sin problemas.

Antes de guardar cada archivo, el script revisa en la página del sonido que la
licencia siga siendo CC0 (dominio público). Si no lo es, se detiene.

También regenera tarjeta_sd/CREDITOS.txt con los datos de cada sonido.

Uso (desde la carpeta raíz del proyecto):

    python3 herramientas/descargar_muestras.py

Solo usa la biblioteca estándar de Python 3, no hay que instalar nada.
"""

import html
import json
import re
import sys
import urllib.request
from pathlib import Path

carpeta_proyecto = Path(__file__).resolve().parent.parent
archivo_lista = carpeta_proyecto / "herramientas" / "muestras.json"
carpeta_destino = carpeta_proyecto / "tarjeta_sd" / "mp3"

cabeceras = {"User-Agent": "Mozilla/5.0 (ejemplo-dfplayer-mini)"}
licencia_cc0 = "creativecommons.org/publicdomain/zero/1.0/"


def descargar(url):
    pedido = urllib.request.Request(url, headers=cabeceras)
    with urllib.request.urlopen(pedido, timeout=60) as respuesta:
        return respuesta.read()


def leer_pagina_sonido(url_pagina):
    pagina = descargar(url_pagina).decode("utf-8", "replace")

    titulo = re.search(r"<title>Freesound - (.*?) by [^<]*</title>", pagina)
    vista_previa = re.search(
        r"https://cdn\.freesound\.org/previews/[^\"]+-hq\.mp3", pagina)
    duracion = re.search(r'data-duration="([^"]*)"', pagina)

    if not (titulo and vista_previa):
        sys.exit(f"No pude leer la página {url_pagina}")

    return {
        "titulo": html.unescape(titulo.group(1)),
        "url_mp3": vista_previa.group(0),
        "duracion": float(duracion.group(1)) if duracion else None,
        "es_cc0": licencia_cc0 in pagina,
    }


def main():
    muestras = json.loads(archivo_lista.read_text(encoding="utf-8"))
    carpeta_destino.mkdir(parents=True, exist_ok=True)

    lineas_creditos = [
        "Muestras de audio de este ejemplo",
        "Todas vienen de freesound.org y tienen licencia CC0 1.0 (dominio público).",
        "https://creativecommons.org/publicdomain/zero/1.0/deed.es",
        "",
    ]

    for muestra in muestras:
        datos = leer_pagina_sonido(muestra["url"])
        if not datos["es_cc0"]:
            sys.exit(f"La licencia de {muestra['url']} ya no es CC0. Revisa la lista.")

        nombre_archivo = f"{muestra['pista']:04d}.mp3"
        ruta_archivo = carpeta_destino / nombre_archivo
        ruta_archivo.write_bytes(descargar(datos["url_mp3"]))

        print(f"{nombre_archivo}  <-  \"{datos['titulo']}\" de {muestra['autoria']}"
              f"  ({datos['duracion']:.1f} s)")

        lineas_creditos.append(
            f"{nombre_archivo}: \"{datos['titulo']}\", de {muestra['autoria']}. "
            f"Freesound, sonido n.º {muestra['id_freesound']}. CC0 1.0. {muestra['url']}")

    (carpeta_destino.parent / "CREDITOS.txt").write_text(
        "\n".join(lineas_creditos) + "\n", encoding="utf-8")
    print(f"\nListo. Archivos en {carpeta_destino.relative_to(carpeta_proyecto)}/")


if __name__ == "__main__":
    main()
