#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>
#include "Jogo/jogo.h"
#include "Menu/menu.h"
#include "Usuario/usuario.h"
#include "Utils/utils.h"
#include "varglobais.h"

// VARIÁVEIS GLOBAIS
int *idLogado;
int *qtdJogos;
float *totalPagar;
Jogo *jogos[100];
int *qtdJogosCarrinho;
Usuario *usuarioLogado = NULL;
bool sair = false;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "pt_BR.utf8");

    Usuario novoUsuario;
    int opcao;
    char *opcoes[] = {
        "Entrar",
        "Cadastrar",
        "Sair"
    };
    
    do {
        imprimirCabecalho("BEM-VINDO (A) AO RETRÔ GAMES!", 29);
        criarMenu(3, opcoes);
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                autenticarUsuario();
                
                if (usuarioLogado != NULL) {
                    do{
                        char *opcoes[] = {
                            "Comprar jogo",
                            "Carrinho de Compras",
                            "Visualizar perfil",
                            "Deslogar"
                        };
                        
                        imprimirCabecalho("INÍCIO", 6);
                        criarMenu(4, opcoes);                    
                        scanf("%d", &opcao);
    
                        switch(opcao){
                            case 1:
                                comprarJogoMenu(jogos, 2);
                                break;
    
                            case 2:
                                carregarQtdJogos();

                                if(*qtdJogosCarrinho == 0){
                                    colorirPrintf("[ VOCÊ NÃO ADICIONOU JOGOS AO CARRINHO ]", YELLOW, true);
                                    system("pause");
                                }
                                else{
                                    carrinhoMenu();
                                }
                                break;
    
                            case 3:
                                visualizarUsuarioMenu();
                                break;
    
                            case 4:
                                break;
    
                            default:
                                colorirPrintf("[ OPÇÃO INVÁLIDA ]", RED, true);
                                system("pause");
                                break;
                        }
                    } while(opcao != 4 && usuarioLogado != NULL);
                }
                break;

            case 2: {
                Usuario novoUsuario;
                cadastrarUsuario(&novoUsuario);
                break;
            }

            case 3:
                printf("\n| Saindo");
                for (int i = 0; i < 3; i++) {
                    Sleep(500);
                    printf(" .");
                    Sleep(500);
                }
                sair = true;
                break;

            default:
                colorirPrintf("[ OPÇÃO INVÁLIDA ]", RED, true);
                system("pause");
                break;
        }

    } while ((opcao != 3 || usuarioLogado == NULL) && sair == false);
}