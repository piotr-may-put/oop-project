#!/usr/bin/env bash
set -euo pipefail

# Katalog główny repozytorium (niezależnie od tego, skąd wywołasz skrypt)
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ENGINE_DIR="$ROOT_DIR/engine"

# Wykryj JDK_HOME
if [ -n "${JAVA_HOME:-}" ] && [ -f "$JAVA_HOME/include/jni.h" ]; then
  JDK_HOME="$JAVA_HOME"
elif command -v javac >/dev/null 2>&1; then
  JAVAC_REAL="$(readlink -f "$(command -v javac)")"
  JDK_HOME="$(cd "$(dirname "$JAVAC_REAL")/.." && pwd)"
else
  JDK_HOME=""
fi

if [ -z "$JDK_HOME" ] || [ ! -f "$JDK_HOME/include/jni.h" ]; then
  echo "Nie znaleziono jni.h. Ustaw JAVA_HOME na katalog JDK." >&2
  exit 1
fi

# Wykryj system operacyjny i nazwę biblioteki
UNAME_S="$(uname -s)"
case "$UNAME_S" in
  Linux*)
    OS_INC="linux"
    OUT_LIB="$ENGINE_DIR/libbridge.so"
    SHARED_FLAGS=(-shared -fPIC)
    ;;
  Darwin*)
    OS_INC="darwin"
    OUT_LIB="$ENGINE_DIR/libbridge.dylib"
    SHARED_FLAGS=(-dynamiclib -fPIC)
    ;;
  *)
    echo "Nieobsługiwany system w tym skrypcie: $UNAME_S (użyj MinGW/MSVC dla .dll)" >&2
    exit 1
    ;;
esac

g++ "${SHARED_FLAGS[@]}" -O2 \
  -I"$JDK_HOME/include" \
  -I"$JDK_HOME/include/$OS_INC" \
  -I"$ENGINE_DIR" \
  "$ENGINE_DIR/main.cpp" \
  -o "$OUT_LIB"

echo "Zbudowano: $OUT_LIB"
