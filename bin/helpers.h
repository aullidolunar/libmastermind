#ifndef MASTERMIND_HELPERS_INC
#define MASTERMIND_HELPERS_INC

#pragma once
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "libMastermindEngine.h"

// --- DETECCIÓN AUTOMÁTICA DE COMPILADOR / SISTEMA ---
#if defined(_MSC_VER) || defined(_WIN32)
    // Si es Visual Studio o Windows, usamos su función nativa
    #define STR_CASE_CMP _stricmp
#else
    // Si es Linux, Mac, GCC o Clang (POSIX), usamos la estándar
    #define STR_CASE_CMP strcasecmp
#endif

// Códigos de color ANSI para la terminal
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_RESET   "\x1b[0m"


bool process_user_guesses(size_t* arr, mastermind_data *ptr_mmd);
void show_numbers(size_t* array, size_t array_size);
bool display_boxes(int* array, mastermind_data *ptr_mmd);
bool read_anwser(const char* ops[], size_t ops_size);

#endif
