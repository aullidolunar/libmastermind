#include "helpers.h"
#include "libMastermindEngine.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/*
 * scan the user inputed numbers
 * arr: array numbers
 * min: lower number
 * max: higher number
 * num: number of boxes
*/
bool process_user_guesses(size_t* arr, mastermind_data *ptr_mmd) {
  size_t min = ptr_mmd->min;
  size_t max = ptr_mmd->max;
  size_t num = ptr_mmd->num;
  size_t found = 0;
  size_t pos = 0;
  char buf[50];

  // Esta variable rastreará si algo falló en cualquier momento del bucle
  bool tiene_errores = false;

  if (!fgets(buf, sizeof(buf), stdin)) return false;

  char* tok = strtok(buf, " \t\r\n");
  while (tok) {
    // 1. Validar si es un número negativo antes de pasarlo a strtoul
    if (tok[0] == '-') {
      printf("-> Error: No se permiten números negativos: %s\n", tok);
      tiene_errores = true;
      tok = strtok(NULL, " \t\r\n");
      continue; // Saltamos al siguiente token sin guardar nada
    }

    char *end;
    size_t val = strtoul(tok, &end, 10);

    // 2. Validar si es un token no numérico
    if (end == tok) {
      printf("-> Error: Token no numérico: %s\n", tok);
      tiene_errores = true;
    }
    // 3. Validar si está fuera del rango
    else if (val < min || val > max) {
      printf("-> Error: Número fuera del rango [%zu-%zu]: %s\n", min, max, tok);
      tiene_errores = true;
    }
    // 4. Si es válido, guardarlo (¡pero solo si aún caben en el arreglo!)
    else {
      if (pos < num) {
        arr[pos] = val;
        pos++;
      }
      found++; // Cuenta los números válidos totales que envió
    }

    tok = strtok(NULL, " \t\r\n");
  }

  // 5. Validaciones finales al salir del bucle
  if (pos < num && !tiene_errores) {
    printf("-> Error: Te hicieron falta números. Ingresaste %zu de %zu.\n", pos, num);
    return false;
  }

  if (found > num) {
    printf("-> Advertencia: Ingresaste más números de los requeridos (%zu de %zu). Ignoré los sobrantes.\n", found, num);
    // Nota: Esto no cancela el intento si los primeros 5 fueron válidos,
    // pero si prefieres penalizarlo, puedes poner 'tiene_errores = true;' aquí.
  }

  // Si acumuló algún error durante el análisis, la entrada no es válida
  if (tiene_errores) {
    return false;
  }

  return true;
}

/*
 * print elements of an array
 * array: array object
 * array_size: size of the array
*/
bool read_anwser(const char* ops[], size_t ops_size) {
  char buf[10];
  if (!fgets(buf, sizeof(buf), stdin)) return false;
  buf[strcspn(buf, "\n")] = '\0';
  for (size_t x = 0; x < ops_size; x++) {
    if (STR_CASE_CMP(ops[x], buf) == 0) return true;
  }
  return false;
}

/*
* parse the output that engine returns
* array: array object
* array_size: size of the array
* returns: correct anwsers
*/
bool display_boxes(int *array, mastermind_data *ptr_mmd) {
  if (ptr_mmd == NULL) {
    return false;
  }
  size_t pos = 0;
  size_t num = ptr_mmd->num;

  // show empty boxes
  if (array == NULL) {
    while (pos < num) {
      printf("[?] ");
      pos++;
    }
    printf("\n");
    return true;
  }
  // show boxes with correct anwsers
  //size_t good_responses = 0;
  while (pos < num) {
    int resp = array[pos];

    if (resp == 0) {
      // ¡Correcto! Mostramos el número en Verde
      printf("[" ANSI_COLOR_GREEN "%zu" ANSI_COLOR_RESET "] ", ptr_mmd->magic_numbers[pos]);
    }
    else if (resp == 1) {
      // El número ingresado es MAYOR que el secreto -> Pista Roja (bájale)
      printf("[" ANSI_COLOR_RED "▼" ANSI_COLOR_RESET "] ");
    }
    else if (resp == -1) {
      // El número ingresado es MENOR que el secreto -> Pista Azul (súbele)
      printf("[" ANSI_COLOR_BLUE "▲" ANSI_COLOR_RESET "] ");
    }

    pos++;
  }
  printf("\n");
  return true;
}
