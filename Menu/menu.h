/* #include "menu.h"
Este arquivo é usado para declarar as structs do nosso programa e criar as funções
que utilizaremos no código. Isso é útil para padronizar as structs em todos os códigos
das funcionalidades que criarmos a respeito do menu. */

#include <stdbool.h>
#include "../Jogo/jogo.h"

#ifndef MENU_H
#define MENU_H

void imprimirLinhas(int quantidade);
void imprimirCabecalho(char funcionalidade[], int qtdCaracteres);
void visualizarUsuarioMenu(); //declaração
void criarMenu(int qtdOpcoes, char *opcoes[]);
void comprarJogoMenu();
void listarJogosMenu(bool buscar);
void visualizarJogoMenu(int idJogo);
void carrinhoMenu();
void finalizarCompraMenu();
void editarUsuarioMenu();

#endif