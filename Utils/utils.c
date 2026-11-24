#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

void colorirPrintf(char frase[], char cor[], bool pularLinha) {
  pularLinha ? printf("\n%s%s\033[0m\n", cor, frase) : printf("%s%s\033[0m", cor, frase);
}

void validarCampo(char *var, int tamanhoVar, char input[], int tipoInput) {
  char varTemp[256];

  bool validar = true;

  while (validar) {
    switch (tipoInput) {
      case 1:
        while (validar) {
          printf("%s", input);
          scanf("%[^\n]", varTemp);
          getchar();

          int i;
          
          for (i = 0; i < strlen(varTemp); i++) {
            if (i == strlen(varTemp) - 1) validar = false;

            if (varTemp[i] == ' ') continue;

            if (!isalpha((unsigned char)varTemp[i]) && !(varTemp[i] & 0x80)) {
              validar = true;
              colorirPrintf("[ SÓ É PERMITIDO INSERIR LETRAS NESSE CAMPO ]\n", RED, true);
              break;
            }
          }
        }  
        break;

      case 2:
        while (validar) {
          printf("%s", input);
          scanf("%s", varTemp);
          getchar();

          int i;

          for (i = 0; i < strlen(varTemp); i++) {
            if (i == strlen(varTemp) - 1) validar = false;

            if (!isdigit(varTemp[i])) {
              validar = true;
              colorirPrintf("[ SÓ É PERMITIDO INSERIR NÚMEROS NESSE CAMPO ]\n", RED, true);
              break;
            }
          }
        }  
        break;

      case 3:
        while (validar) {
          printf("%s", input);
          scanf("%s", varTemp);
          getchar();

          const char* dominiosComuns[] = {
            "@gmail.com",
            "@outlook.com",
            "@hotmail.com",
            "@yahoo.com",
            "@icloud.com",
            "@live.com",
            "@aol.com",
            "@protonmail.com",
            "@uol.com.br",
            "@bol.com.br",
            "@terra.com.br"
          };

          for (int i = 0; i < 11; i++) {
            if (strstr(varTemp, dominiosComuns[i]) != NULL) {
              validar = false;
              break;
            }
          }

          if (validar == true) colorirPrintf("[ ESSE CAMPO NECESSITA DE UM DOMÍNIO (EX: @gmail.com) ]\n", RED, true);
        }  
    }

    if (strlen(varTemp) > tamanhoVar) {
      char menssagem[100];
      sprintf(menssagem, "[ ESSE CAMPO PODE RECEBER NO MÁXIMO %d CARACTERES ]\n", tamanhoVar - 1);
      colorirPrintf(menssagem, RED, true);
      validar = true;
    }
  }

  strcpy(var, varTemp);
}

