#!/usr/bin/env bash
# Copia en <dest>/lib/deps las librerías de Homebrew que Wine carga en tiempo de ejecución
# (freetype, gnutls, MoltenVK, SDL2) y TODAS sus dependencias, incluidas las que se
# referencian como @rpath/... o @loader_path/... (p. ej. libbrotlicommon, que pide libbrotlidec).
# Después comprueba que cada dependencia se pueda resolver dentro de lib/deps o del sistema.
#
# Uso: scripts/bundle-deps.sh <carpeta-de-wine> [paquete-brew ...]
# openover apunta DYLD_FALLBACK_LIBRARY_PATH a <carpeta-de-wine>/lib/deps.
set -euo pipefail

dest="$1/lib/deps"; shift
pkgs=("$@"); ((${#pkgs[@]})) || pkgs=(freetype gnutls molten-vk sdl2)
brew_prefix="$(brew --prefix)"
mkdir -p "$dest"

realpath_py() { python3 -c 'import os,sys;print(os.path.realpath(sys.argv[1]))' "$1"; }

# Busca una dependencia @rpath/@loader_path por su nombre junto al archivo que la pide y en Homebrew.
resolve_relative() {
  local name="$1" from_dir="$2" c
  for c in "$from_dir/$name" "$brew_prefix/lib/$name" "$brew_prefix"/opt/*/lib/"$name"; do
    [[ -e "$c" ]] && { printf '%s\n' "$c"; return 0; }
  done
  return 1
}

queue=()
for p in "${pkgs[@]}"; do
  for f in "$(brew --prefix "$p")"/lib/*.dylib; do [[ -e "$f" ]] && queue+=("$f"); done
done

seen=" "
while ((${#queue[@]})); do
  f="${queue[0]}"; queue=("${queue[@]:1}")
  real="$(realpath_py "$f")"
  # Guardamos el archivo con su nombre real y con el nombre con el que se le pide.
  for n in "$(basename "$real")" "$(basename "$f")"; do
    [[ -e "$dest/$n" ]] || cp "$real" "$dest/$n"
  done
  [[ "$seen" == *" $real "* ]] && continue
  seen+="$real "
  while read -r dep; do
    case "$dep" in
      "$brew_prefix"/*) queue+=("$dep") ;;
      @rpath/*|@loader_path/*)
        if r="$(resolve_relative "$(basename "$dep")" "$(dirname "$real")")"; then queue+=("$r")
        else echo "AVISO: no encuentro $dep (pedido por $real)" >&2; fi ;;
    esac
  done < <(otool -L "$real" | tail -n +2 | awk '{print $1}')
done

# Que cada librería busque también en su propia carpeta, y volver a firmar (ad hoc) tras modificarla.
for f in "$dest"/*.dylib; do
  chmod u+w "$f"
  install_name_tool -add_rpath @loader_path "$f" 2>/dev/null || true
  codesign -f -s - "$f" >/dev/null 2>&1 || true
done

# Comprobación: ninguna dependencia puede quedar sin resolver.
missing=0
for f in "$dest"/*.dylib; do
  while read -r dep; do
    case "$dep" in
      /usr/lib/*|/System/*) ;;
      *) [[ -e "$dest/$(basename "$dep")" ]] || { echo "FALTA: $(basename "$f") -> $dep" >&2; missing=1; } ;;
    esac
  done < <(otool -L "$f" | tail -n +2 | awk '{print $1}')
done
ls -1 "$dest"
((missing == 0)) || { echo "Hay dependencias sin empaquetar" >&2; exit 1; }
echo "Todas las dependencias están en $dest"
