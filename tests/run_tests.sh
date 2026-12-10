#!/bin/sh
# Pruebas no interactivas: partidas guionizadas por stdin.
set -u
cd "$(dirname "$0")/.." || exit 1
BIN="${EPIC_QUEST_BIN:-./epic-quest}"
FAILURES=0

run_case() {
    name="$1"
    input="$2"
    expected="$3"
    output=$(printf '%s' "$input" | "$BIN" --no-color 2>&1)
    status=$?
    if [ "$status" -ne 0 ]; then
        echo "FAIL $name (exit $status)"
        FAILURES=$((FAILURES + 1))
        return
    fi
    case "$output" in
        *"$expected"*) echo "ok   $name" ;;
        *)
            echo "FAIL $name (no aparece: $expected)"
            FAILURES=$((FAILURES + 1))
            ;;
    esac
}

# 1. Partida completa de la historia 1 en fácil
run_case "historia1-completa" "1
Javier
1
1
1
DagobertoHernanBertolfo
13
1,3,6,4,2,5
3
50
10
17
domingo
5
n
" "Pruebas superadas: 9/9"

# 2. Menú inválido, fallo, pista y acierto en la historia 2
run_case "fallo-y-pista" "9
1
Javier
2
2
2
42
pista
59
salir
n
" "Pista (-2 monedas)"

# 3. Comandos: ayuda, inventario, estado, pausa y respuesta vacía
run_case "comandos" "1
Javier
3
1
2

ayuda
inventario
estado
pausa

salir
n
" "Comandos durante un acertijo"

# 4. Guardar y cargar
rm -f epic-quest.save
run_case "guardar" "1
Javier
1
2
1
59
guardar
salir
n
" "Partida guardada"
run_case "cargar" "2
salir
n
" "Partida cargada: Javier, prueba 2"
rm -f epic-quest.save

# 5. EOF inmediato: salir limpiamente
run_case "eof" "" "Menú principal"

# 6. Tienda: comprar la solución y escribirla
run_case "tienda" "1
Javier
5
1
1
tienda
DagobertoHernanBertolfo
salir
n
" "Solución comprada"

# 7. Flags
for flag in "--help" "--version"; do
    if "$BIN" "$flag" >/dev/null 2>&1; then
        echo "ok   flag $flag"
    else
        echo "FAIL flag $flag"
        FAILURES=$((FAILURES + 1))
    fi
done

if [ "$FAILURES" -ne 0 ]; then
    echo "$FAILURES prueba(s) fallaron"
    exit 1
fi
echo "Todas las pruebas pasan"
