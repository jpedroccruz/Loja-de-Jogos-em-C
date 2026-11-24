/* #include "usuario.h"
Este arquivo é usado para declarar as structs do nosso programa e criar as funções
que utilizaremos no código. Isso é útil para padronizar as structs em todos os códigos
das funcionalidades que criarmos a respeito do usuário. */

#include <stdbool.h>

#ifndef USUARIO_H 
#define USUARIO_H 

typedef struct {
    int id, idJogo, idLogado, qtdJogo;
} Carrinho;

typedef struct {
    int dia, mes, ano;
} Data;

typedef struct {
    char rua[40], bairro[20], numero[5], cep[9], cidade[40], uf[3];
} Endereco;

typedef struct {
    char nomeCompleto[50], nomeUsuario[50], email[50], telefone[13], tipoDeConta, senha[32];
    Data dataNascimento;
    Endereco endereco;
    float saldo;
    int id;
} Usuario;


int gerarProximoId(char nomeArquivo[]);
bool autenticarSenha(char senha[], char usuario[]);
bool obterSenhaUsuario(Usuario *usuario, bool confirmarSenha);
void cadastrarUsuario(Usuario *usuario);
Usuario* autenticarUsuario();
void adicionarAoCarrinho(int idJogo);
void ativarContaEmpresarial();
void deletarJogoCarrinho(int idJogo);
void finalizarCompra();
void deletarUsuario();
void editarCarrinho(int idJogo);
bool editarUsuario();
void ativarContaEmpresarial();
// void visualizarJogosVendidos();

#endif