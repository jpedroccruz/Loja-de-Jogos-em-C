#include <stdio.h>
#include <stdbool.h>

#ifndef UTILS_H
#define UTILS_H

#define RED     "\033[31m"
#define BLACK   "\033[30m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYANE   "\033[36m"
#define WHITE   "\033[37m"

void colorirPrintf(char frase[], char color[], bool pularLinha);
void validarCampo(char *var, int tamanhoVar, char input[], int tipoInput);

#endif