# Epic Quest

![Epic Quest](assets/logo.svg)

*A text-adventure riddle game in C11: two stories, nineteen riddles, lives, coins, hints, inventory and save/load. Spanish UI, no external dependencies.*

Aventura de texto y acertijos para terminal. Elige personaje, escoge una de las dos historias y resuelve sus pruebas para avanzar: fallar cuesta vidas, las monedas compran pistas o la solución, y cada prueba superada deja un objeto en tu inventario.

- **La caída de Roma** — Lleva un mensaje a Roma atravesando los Pirineos, negocia con godos y tlictamidos, cruza a Constantinopla y plantéale cara a Plutón. 9 pruebas.
- **Disharmony** — Escapa de una megalópolis distópica del año 3069 siguiendo a un mercader ciego que quizá no es de fiar. 10 pruebas.

## Compilar y jugar

Requisitos: un compilador de C11 (gcc, clang o MSVC). Sin dependencias externas.

```bash
make
./epic-quest
```

O con CMake:

```bash
cmake -S . -B build
cmake --build build
./build/epic-quest
```

En Windows puedes compilar con CMake y Visual Studio, o con MinGW usando `make`. El juego busca las historias en `data/`, en `../data/`, junto al ejecutable o en la ruta de la variable `EPIC_QUEST_DATA`.

Opciones: `--no-color` desactiva los colores (también se respeta `NO_COLOR`), `--help` y `--version`.

## Cómo se juega

1. Crea tu personaje: Caballero, Hada, Sabio, Juglar, Nigromante o uno personalizado.
2. Elige historia y dificultad (fácil, normal o difícil): cambian vidas, monedas y el precio de las pistas.
3. Lee cada escena y escribe tu respuesta. No importan mayúsculas, acentos ni espacios: `dagoberto hernan bertolfo` vale igual que `DagobertoHernanBertolfo`.
4. Acertar da puntos y una moneda; fallar quita una vida. Si te quedas sin vidas, fin de la aventura.

Comandos durante un acertijo:

| Comando | Qué hace |
|---|---|
| `pista` | Compra una pista con monedas |
| `tienda` | Compra la solución (cuesta más) |
| `inventario` | Muestra tus objetos |
| `estado` | Vidas, monedas y puntuación |
| `guardar` | Guarda la partida en `epic-quest.save` |
| `pausa` | Pausa hasta pulsar Enter |
| `ayuda` | Muestra los comandos |
| `salir` | Termina la partida |

Al terminar verás un resumen con puntuación, intentos, pistas usadas, tiempo e inventario, y podrás rejugar.

## Estructura

```text
src/
  main.c    Argumentos (--help, --version, --no-color) y arranque
  game.c    Menús, bucle de juego, puntuación y comandos
  story.c   Carga de historias desde datos y comparación de respuestas
  input.c   Lectura segura por líneas
  save.c    Guardar/cargar partida (clave=valor)
data/
  historia1.txt   La caída de Roma (9 pruebas)
  historia2.txt   Disharmony (10 pruebas)
tests/
  run_tests.sh    Partidas guionizadas por stdin
assets/logo.svg
Makefile · CMakeLists.txt · .github/workflows/ci.yml
```

Las historias son datos, no código: cada fichero usa marcadores `@TITULO`, `@PROLOGO`, `@PRUEBA`, `@RESPUESTA` (admite alternativas con `|`), `@PISTA`, `@OBJETO`, `@EXITO` y `@FINAL`. Puedes corregir un acertijo o añadir una prueba editando el texto.

## Pruebas

```bash
make test
```

Ejecuta partidas completas guionizadas: historia 1 entera, fallo con pista, comandos, guardar/cargar, tienda, EOF y flags. El proyecto compila sin avisos con `-Wall -Wextra -Wpedantic -Werror` y la CI repite build y pruebas en cada push.

## Origen y créditos

Epic Quest nació como proyecto en equipo de **Jaime Alonso Poyatos**, **Eduardo Huélamo Castellanos** y **Javier Escudero García**, publicado originalmente como `twIQ_2021-epic_quest`. Los objetivos eran practicar funciones, vectores y ficheros en C creando un juego entretenido.

Esta es la edición mejorada y mantenida por **Javier Escudero**: código reescrito y modular, entrada segura, dificultad, puntuación, inventario, guardado, pruebas y CI, conservando las historias y acertijos originales con la ortografía corregida. El detalle de cambios y fallos corregidos está en [CHANGELOG.md](CHANGELOG.md).

## Licencia

GPL-3.0, como el proyecto original. Consulta [LICENSE](LICENSE).

## Roadmap

- Más historias usando el mismo formato de datos.
- Tabla de puntuaciones local.
- Modo contrarreloj por prueba.
- Capturas y GIF de gameplay en el README.
