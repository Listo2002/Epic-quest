#ifndef EPIC_QUEST_GAME_H
#define EPIC_QUEST_GAME_H

#define EQ_MAX_ITEMS 16
#define EQ_NAME_SIZE 64
#define EQ_SAVE_FILE "epic-quest.save"

typedef struct {
    char player[EQ_NAME_SIZE];
    char character[EQ_NAME_SIZE];
    int story_id;      /* 1 = Roma, 2 = Disharmony */
    int difficulty;    /* 1 fácil, 2 normal, 3 difícil */
    int scene;         /* índice de la prueba actual */
    int lives;
    int coins;
    int score;
    int attempts;
    int hints_used;
    char inventory[EQ_MAX_ITEMS][EQ_NAME_SIZE];
    int item_count;
    long elapsed_seconds; /* tiempo acumulado de sesiones anteriores */
} GameState;

/* Ejecuta el juego completo. Devuelve 0 al salir con normalidad. */
int game_run(int use_color, const char *argv0);

/* Guardado/carga en un fichero de texto clave=valor. 1 si ok. */
int save_write(const GameState *state, const char *path);
int save_read(GameState *state, const char *path);

#endif
