#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <time.h>
#include "libMastermindEngine.h"
#include "helpers.h"

int main(void) {
  srand(time(NULL));
  int error_code = 0;
  size_t min = 1;
  size_t max = 10;
  size_t num = 4;

  mastermind_data* ptr = mastermind_init(min, max, num, &error_code);
  if (ptr == NULL) {
    printf("Error code: %d\n", error_code);
    return 1;
  }

  size_t *user_numbers = malloc(sizeof(size_t) * num);
  if (user_numbers == NULL) {
    printf("No room for user numbers\n");
    mastermind_clean(&ptr);
    return 1;
  }

  int* output = malloc(sizeof(int) * num);
  if (output == NULL) {
    printf("No room for engine response\n");
    mastermind_clean(&ptr);
    return 1;
  }

  printf("Bievenidos al juego de Mastermind\n");
  printf("Dentro de estas cajas hay números escondidos entre %zu y %zu sin repetir:\n", min, max);
  printf("Si te equivocas de dejaré pistas:\n");
  printf("[▼]: el número que ingresaste es mayor, intenta con uno menor\n");
  printf("[▲]: el número que ingresaste es menor, intenta con uno mayor\n");
  display_boxes(NULL, ptr);
  printf("¡Inicia juego!\n");

  bool res = true;
  bool game_on = mastermind_game_set_status(ptr, true);
  const char* responses[] = { "y", "s", "yes", "si" };
  size_t responses_size = sizeof(responses)/sizeof(responses[0]);
  while (game_on) {
    do {
      printf("Ingresa %zu números separados por espacio: ", num);
      res = process_user_guesses(user_numbers, ptr);
      if (!res) {
        printf("Vamos a intentarlo de nuevo\n");
      }
    } while(!res);

    int op = mastermind_test_guesses(ptr, user_numbers, output);
    if (op != RETURN_OK) {
      printf("mastermind_test_guesses returned: %i\n", op);
    } else {
      printf("Output: \n");
      display_boxes(output, ptr);
      printf("Score: %zu\n", ptr->correct);
      bool user_wins = mastermind_game_user_wins(ptr);
      if (user_wins) {
        printf("¡Felicidades!\n");
        break;
      }
    }
    printf("Deseas otro intento? s/n ");
    game_on = read_anwser(responses, responses_size);
  }
  mastermind_game_set_status(ptr, false);
  free(output);
  output = NULL;
  free(user_numbers);
  user_numbers = NULL;
  mastermind_clean(&ptr);
  printf("Juego terminado. Buen día\n");
  return 0;
}
