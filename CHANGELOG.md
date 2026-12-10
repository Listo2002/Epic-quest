# Changelog

## 2.0.0 — Edición de Javier Escudero

Reescritura completa del juego original de equipo, manteniendo las dos
historias y sus acertijos.

### Añadido
- Estructura modular en C11: `main`, `game`, `story`, `input`, `save`.
- Historias como datos editables (`data/historia1.txt`, `data/historia2.txt`)
  con marcadores; textos con ortografía corregida y UTF-8.
- Dificultad independiente de la historia (fácil/normal/difícil) con
  vidas, monedas y coste de pistas según nivel.
- Puntuación, inventario de objetos por prueba, resumen final con
  tiempo, intentos y pistas usadas, y opción de rejugar.
- Comandos en partida: `pista`, `tienda`, `inventario`, `estado`,
  `guardar`, `pausa`, `ayuda`, `salir`.
- Guardar/cargar partida en `epic-quest.save` (texto clave=valor).
- Personaje personalizado además de los cinco originales.
- Colores ANSI opcionales (`--no-color`, `NO_COLOR`), `--help`, `--version`.
- Respuestas tolerantes: ignoran mayúsculas, acentos, espacios y signos.
- Makefile, CMake, CI con GitHub Actions y pruebas guionizadas (`make test`).

### Corregido respecto al original
- `gets()` y `scanf("%s")` sin límites (desbordamiento de buffer) →
  lectura por líneas con tamaño fijo y descarte del exceso.
- `fflush(stdin)` (comportamiento indefinido) eliminado.
- `system("cls")` / `system("color")`, solo Windows → salida portable.
- Variables sin inicializar (`j`, `h`, `partes`) que decidían el flujo.
- Lectura de ficheros con `while (!feof(...))` sin comprobar límites ni
  errores de apertura antes de usar los punteros.
- Arrays gigantes en pila (varios `char[10000]` y la estructura de
  respuestas) → memoria dinámica acotada.
- La tienda permitía comprar con 1 moneda algo que costaba 2, dejando
  las monedas en negativo; ahora exige saldo suficiente.
- Codificación ISO-8859/CRLF y `setlocale("Spanish")` → UTF-8 portable.
- Respuesta del acertijo de las comisarías (historia 2): la correcta es
  la B, no la A como estaba programado. B acumula 105, 230, 375...
  frente a los 100, 220, 360... de A.
- La historia y la dificultad ya no van atadas: antes la historia 2
  era siempre el modo con menos vidas y monedas.

### Origen
Proyecto original en equipo de Jaime Alonso Poyatos, Eduardo Huélamo
Castellanos y Javier Escudero García, publicado como
`twIQ_2021-epic_quest`. Esta edición la mantiene Javier Escudero.
Licencia GPL-3.0, como el original.
