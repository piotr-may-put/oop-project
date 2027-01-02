#!/usr/bin/env bash
set -euo pipefail

# Katalog główny repozytorium (niezależnie od tego, skąd wywołasz skrypt)
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ENGINE_DIR="$ROOT_DIR/engine"
INC_DIR="$ENGINE_DIR/inc"
BRIDGE_JAVA="$ROOT_DIR/gui/src/main/java/project/Bridge.java"

resolve_path() {
  local p="$1"
  if command -v cygpath >/dev/null 2>&1; then
    cygpath -u "$p"
  else
    printf '%s\n' "$p"
  fi
}

resolve_javac() {
  local javac_cmd="$1"
  if readlink -f "$javac_cmd" >/dev/null 2>&1; then
    readlink -f "$javac_cmd"
    return
  fi

  # Fallback dla starszych środowisk bez readlink -f
  local dir link target
  dir="$(cd "$(dirname "$javac_cmd")" && pwd)"
  link="$(basename "$javac_cmd")"
  while [ -L "$dir/$link" ]; do
    target="$(readlink "$dir/$link")"
    case "$target" in
      /*) dir="$(dirname "$target")"; link="$(basename "$target")" ;;
      *)  dir="$(cd "$dir/$(dirname "$target")" && pwd)"; link="$(basename "$target")" ;;
    esac
  done
  printf '%s/%s\n' "$dir" "$link"
}

# Wykryj JDK_HOME
JDK_HOME=""
if [ -n "${JAVA_HOME:-}" ]; then
  JAVA_HOME_NORM="$(resolve_path "$JAVA_HOME")"
  if [ -f "$JAVA_HOME_NORM/include/jni.h" ]; then
    JDK_HOME="$JAVA_HOME_NORM"
  fi
fi

if [ -z "$JDK_HOME" ] && command -v javac >/dev/null 2>&1; then
  JAVAC_REAL="$(resolve_javac "$(command -v javac)")"
  CANDIDATE_JDK="$(cd "$(dirname "$JAVAC_REAL")/.." && pwd)"
  if [ -f "$CANDIDATE_JDK/include/jni.h" ]; then
    JDK_HOME="$CANDIDATE_JDK"
  fi
fi

if [ -z "$JDK_HOME" ] || [ ! -f "$JDK_HOME/include/jni.h" ]; then
  echo "Nie znaleziono jni.h. Ustaw JAVA_HOME na katalog JDK." >&2
  exit 1
fi

# Wybierz javac z wykrytego JDK (z fallbackiem na PATH)
JAVAC_BIN="$JDK_HOME/bin/javac"
if [ ! -x "$JAVAC_BIN" ] && [ -x "$JAVAC_BIN.exe" ]; then
  JAVAC_BIN="$JAVAC_BIN.exe"
elif [ ! -x "$JAVAC_BIN" ]; then
  JAVAC_BIN="$(command -v javac || true)"
fi

if [ -z "$JAVAC_BIN" ]; then
  echo "Nie znaleziono kompilatora javac do wygenerowania project_Bridge.h." >&2
  exit 1
fi

if [ ! -f "$BRIDGE_JAVA" ]; then
  echo "Nie znaleziono pliku źródłowego Bridge.java: $BRIDGE_JAVA" >&2
  exit 1
fi

# Wykryj system operacyjny i nazwę biblioteki
UNAME_S="$(uname -s)"
case "$UNAME_S" in
  Linux*)
    OS_INC="linux"
    OUT_LIB="$ENGINE_DIR/src/libbridge.so"
    SHARED_FLAGS=(-shared -fPIC)
    ;;
  Darwin*)
    OS_INC="darwin"
    OUT_LIB="$ENGINE_DIR/src/libbridge.dylib"
    SHARED_FLAGS=(-dynamiclib -fPIC)
    ;;
  MINGW*|MSYS*|CYGWIN*)
    OS_INC="win32"
    OUT_LIB="$ENGINE_DIR/src/bridge.dll"
    SHARED_FLAGS=(-shared)
    ;;
  *)
    echo "Nieobsługiwany system w tym skrypcie: $UNAME_S" >&2
    exit 1
    ;;
esac

if ! command -v g++ >/dev/null 2>&1; then
  echo "Nie znaleziono kompilatora g++. Zainstaluj MinGW-w64 / MSYS2 albo użyj build.ps1 (MSVC)." >&2
  exit 1
fi

mkdir -p "$INC_DIR"

# Generowanie nagłówka JNI (project_Bridge.h)
"$JAVAC_BIN" -h "$INC_DIR" "$BRIDGE_JAVA"
echo "Wygenerowano nagłówek: $INC_DIR/project_Bridge.h"

SRC_FILES=()
for f in "$ENGINE_DIR"/src/*.cpp; do
  if [ "$(basename "$f")" != "main.cpp" ]; then
    SRC_FILES+=("$f")
  fi
done

g++ "${SHARED_FLAGS[@]}" -std=c++17 -O2 -Wall -Wextra \
  -I"$JDK_HOME/include" \
  -I"$JDK_HOME/include/$OS_INC" \
  -I"$INC_DIR" \
  "${SRC_FILES[@]}" \
  -o "$OUT_LIB"

echo "Zbudowano: $OUT_LIB"
