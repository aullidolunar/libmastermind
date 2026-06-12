import os
import sys
from pathlib import Path
import subprocess

# 0. Tenemos argumentos?
if len(sys.argv) == 1:
    print('This script is meant to be run with meson or cmake as internal packer')
    exit(1)

# 1. Toma los argumentos de meson.build
sevenzip = sys.argv[1] # ruta de 7z
package_name = sys.argv[2] # nombre del paquete
project_dir = sys.argv[3] # ruta del directorio de proyecto
myfiles = sys.argv[4:] # Lo que nos mande empaquetar meson.build o CMakeLists.txt

# 2. Elementos a empaquetar
pro_files = []

# 3. Obtener rutas del empaquetador
curdir = Path(project_dir)
dirname = curdir.name
root_dir = curdir.parent

# 4. Generamos los elementos del empaquetador
for obj in myfiles:
    item = Path(dirname) / obj
    elem = root_dir / item
    if elem.exists():
        pro_files.append(str(item))

# 5. Genera comando del empaquetador
sevenzip_cmd = [
  sevenzip,
  'a',
  '-y',
  '-bb0',
  package_name,
  *pro_files
]

# 6. Hacemos respaldo del directorio actual
os.chdir(root_dir)

# 7. Ejecutamos empaquetador
subprocess.run(sevenzip_cmd)

# 8. Volvemos al directorio actual
os.chdir(curdir)
