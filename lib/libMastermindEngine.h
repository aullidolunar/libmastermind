#ifndef LIBMASTERMINDENGINE_INC
#define LIBMASTERMINDENGINE_INC

#pragma once
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#if defined(_WIN32) || defined(__CYGWIN__)
  #ifdef BUILDING_MASTERMIND_LIB
    #define MASTERMIND_API __declspec(dllexport)
  #else
    #define MASTERMIND_API __declspec(dllimport)
  #endif
#else
  #if __GNUC__ >= 4
    #define MASTERMIND_API __attribute__ ((visibility ("default")))
  #else
    #define MASTERMIND_API
  #endif
#endif

typedef struct {
  size_t* magic_numbers; // array for magic_numbers
  size_t num; // number of boxes
  size_t max; // max number for the generator
  size_t min; // min number for the generator
  size_t correct; // good ones counter
  bool is_playing; // playing status
} mastermind_data;

enum {
  RETURN_OK = 0,
  MIN_GET_MAX, // min is greater or equal to max
  NUM_GT_ROOM, // not enough boxes for num
  BAD_INST_ALLOC, // not enough memory for main instance
  BAD_MN_ALLOC, // not enough memory for magic_numbers
  BAD_ENG_ALLOC // not enough memory for engine response
};

MASTERMIND_API mastermind_data* mastermind_init(size_t min, size_t max, size_t num, int* error_code);
MASTERMIND_API int mastermind_test_guesses(mastermind_data* ptr, size_t* user_guesses, int* output);
MASTERMIND_API void mastermind_clean(mastermind_data** ptr);
MASTERMIND_API bool mastermind_game_set_status(mastermind_data *ptr, bool status);
MASTERMIND_API bool mastermind_game_user_wins(mastermind_data *ptr);


#endif
