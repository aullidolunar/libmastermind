#include "libMastermindEngine.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/*
 * engine starter
 * min: valor mínimo
 * max: valor máximo
 * num: cantidad de números a generar
 * error_code: regresa el número de error
*/
MASTERMIND_API mastermind_data* mastermind_init(size_t min, size_t max, size_t num, int* error_code) {
  *error_code = 0;
  // sanity checks:
  if (min >= max) {
    *error_code = MIN_GET_MAX;
    return NULL;
  }
  if (num > (max - min + 1)) {
    *error_code = NUM_GT_ROOM;
    return NULL;
  }
  // create main instance
  mastermind_data* ptr = malloc(sizeof(mastermind_data));
  if (ptr == NULL) {
    *error_code = BAD_INST_ALLOC;
    return NULL;
  }
  ptr->magic_numbers = malloc(num * sizeof(size_t));
  if (ptr->magic_numbers == NULL) {
    *error_code = BAD_MN_ALLOC;
    free(ptr);
    return NULL;
  }
  // asign magic_numbers:
  for (size_t pos = 0; pos < num; pos++) {
    size_t candidate;
    bool is_duplicate;

    do {
      is_duplicate = false;
      candidate = (rand() % (max - min + 1)) + min;

      // Comprobamos si el candidato ya está en el array
      for (size_t j = 0; j < pos; j++) {
        if (ptr->magic_numbers[j] == candidate) {
          is_duplicate = true;
          break;
        }
      }
    } while (is_duplicate);

    ptr->magic_numbers[pos] = candidate;
  }
  ptr->min = min;
  ptr->max = max;
  ptr->num = num;
  ptr->correct = 0;
  ptr->is_playing = false;
  return ptr;
}

/*
 * compares user numbers againts engine generated
 * ptr: engine object
 * user_guesses: array of numbers
 * engine_out: array of correct anwsers
*/
MASTERMIND_API int mastermind_test_guesses(mastermind_data* ptr, size_t* user_guesses, int* output) {
  // sanity check
  if (ptr == NULL) {
    return BAD_INST_ALLOC;
  }
  if (ptr->magic_numbers == NULL) {
    return BAD_MN_ALLOC;
  }
  if (output == NULL) {
    return BAD_ENG_ALLOC;
  }
  size_t min = ptr->min;
  size_t max = ptr->max;
  size_t num = ptr->num;
  if (min >= max) {
    return MIN_GET_MAX;
  }
  if (num > (max - min + 1)) {
    return NUM_GT_ROOM;
  }
  // some alias:
  const size_t* magic_numbers = ptr->magic_numbers;
  size_t correct = 0;

  // begin
  for (size_t i = 0; i < num; i++) {
    if (user_guesses[i] < magic_numbers[i]) {
      output[i] = -1; // not correct: user number is smaller
    }
    else if (user_guesses[i] > magic_numbers[i]) {
      output[i] = 1; // not correct: user number is greater
    }
    else {
      output[i] = 0; // correct!
      correct++;
    }
  }
  ptr->correct = correct;

  return RETURN_OK;
}

MASTERMIND_API bool mastermind_game_set_status(mastermind_data *ptr, bool status) {
  ptr->is_playing = status;
  return status;
}

MASTERMIND_API bool mastermind_game_user_wins(mastermind_data *ptr) {
  return ptr->correct == ptr->num;
}

/*
 * engine shutdown and cleaner
 * ptr: pointer of engine object
*/
MASTERMIND_API void mastermind_clean(mastermind_data** ptr) {
  if (ptr == NULL || *ptr == NULL || (*ptr)->magic_numbers == NULL) {
    return;
  }
  free((*ptr)->magic_numbers);
  (*ptr)->magic_numbers = NULL;
  (*ptr)->num = 0;
  (*ptr)->max = 0;
  (*ptr)->min = 0;
  (*ptr)->correct = 0;
  (*ptr)->is_playing = false;
  free(*ptr);
  *ptr = NULL;
}

