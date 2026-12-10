#ifndef EPIC_QUEST_STORY_H
#define EPIC_QUEST_STORY_H

/* Una escena = narración + acertijo + desenlace. Los datos viven en
 * data/historiaN.txt con marcadores @CLAVE, así el contenido se puede
 * editar sin tocar el código. */
typedef struct {
    char *intro;     /* narración y enunciado del acertijo */
    char *success;   /* texto al resolverlo */
    char *hint;      /* pista comprable */
    char *item;      /* objeto que se consigue (puede ser NULL) */
    char **answers;  /* respuestas aceptadas */
    int answer_count;
} Scene;

typedef struct {
    char *title;
    char *prologue;
    char *ending;
    Scene *scenes;
    int scene_count;
} Story;

/* Carga una historia desde un fichero de datos. Devuelve 1 si ok. */
int story_load(const char *path, Story *story);
void story_free(Story *story);

/* Compara la respuesta del jugador con las aceptadas, ignorando
 * mayúsculas, acentos, espacios y signos de puntuación. */
int story_answer_matches(const Scene *scene, const char *input);

#endif
