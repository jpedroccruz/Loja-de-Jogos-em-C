/* #include "jogo.h"
Este arquivo é usado para declarar as structs do nosso programa e criar as funções
que utilizaremos no código. Isso é útil para padronizar as structs em todos os códigos
das funcionalidades que criarmos a respeito do jogo. */

#include "../Usuario/usuario.h"

#ifndef JOGOS_H
#define JOGOS_H

typedef struct {
    char nome[30], nomeVendedor[50], genero[20], descricao[200], desenvolvedora[20];
    Data dataLancamento;
    float preco;
    int estoque, id;
} Jogo; 

int escolherJogo();
void mostrarJogo(Jogo *jogo);
void listarJogos();
void buscarJogo();
void visualizarJogo(int idJogo);
void visualizarJogoCarrinho();
void carregarJogos();
void mostrarJogoCarrinho(Jogo *jogo, int qtdJogo);
void listarJogosCarrinho(int idJogoUnico, bool jogoUnico);
void carregarQtdJogos();
void cadastrarJogo(Jogo *novoJogo);
void mostrarVenda(Jogo *jogo);
void listarVendas();
// void listarJogosAVenda();
// void editarJogoAVenda();
// void excluirJogoAVenda();

#endif