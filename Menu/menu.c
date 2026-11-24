#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <locale.h>
#include <conio.h>
#include <ctype.h>
#include "../Menu/menu.h"
#include "../Jogo/jogo.h"
#include "../Usuario/usuario.h"
#include "../varglobais.h"
#include "../Utils/utils.h"

void imprimirLinhas(int quantidade) {
    printf("\n");
    
    for (int i = 0; i < quantidade; i++) {
        colorirPrintf("=", MAGENTA, false);
    }

    printf("\n");
}

void imprimirCabecalho(char funcionalidade[], int qtdCaracteres) {
    char cabecalho[100];
    int tamanhoCabecalho;

    system("cls");
    sprintf(cabecalho, "========================= %s =========================", funcionalidade);
    
    tamanhoCabecalho = 52 + qtdCaracteres;
    int ajuste = (tamanhoCabecalho % 2 == 0 ? 0 : 1);
    
    imprimirLinhas(tamanhoCabecalho);

    colorirPrintf("=", MAGENTA, false);
    for (int i = 0; i < ((tamanhoCabecalho - 13) / 2) - 1; i++) {
        colorirPrintf("-", MAGENTA, false);
    }

    colorirPrintf(" RETRÔ GAMES ", MAGENTA, false);

    for (int i = 0; i < ((tamanhoCabecalho - 13) / 2) - ajuste; i++) {
        colorirPrintf("-", MAGENTA, false);
    }
    colorirPrintf("=", MAGENTA, false);

    imprimirLinhas(tamanhoCabecalho);
    colorirPrintf(cabecalho, MAGENTA, false);
    imprimirLinhas(tamanhoCabecalho);
}

void criarMenu(int qtdOpcoes, char *opcoes[]) {
    for(int i=1; i<=qtdOpcoes; i++){
        printf("\n[ %d ] %s", i, opcoes[i-1]);
    }
    printf("\n");
    imprimirLinhas(22);
    printf("| Insira uma opção > ");
}

void carrinhoMenu() {
    int escolha;
    char *opcoes[] = {
        "Finalizar compra",
        "Editar quantidade de produtos",
        "Deletar produto do carrinho",
        "Voltar"
    };
    
    do {
        imprimirCabecalho("CARRINHO DE COMPRAS", 19);
        listarJogosCarrinho(0, false);
        criarMenu(4, opcoes);
        scanf("%d", &escolha);

        switch(escolha) {
            case 1:
                finalizarCompra();
                escolha = 4;
                break;
            
            case 2: {
                int idJogo = escolherJogo();
                editarCarrinho(idJogo);
                break;
            }     
                
            case 3: {
                int idJogo = escolherJogo();
                deletarJogoCarrinho(idJogo);
                break;
            }
            
            case 4:
                return;
                break;

            default:
                colorirPrintf("[ OPÇÃO INVÁLIDA ]", RED, true);
                system("pause");
                break;
        }
    } while(escolha != 4);
}

void visualizarJogoMenu(int idJogo) {
    int escolha;
    char *opcoes[] = {
        "Comprar",
        "Adicionar ao carrinho",
        "Voltar"
    };
    
    system("cls");
    imprimirCabecalho("VISUALIZAR PRODUTO", 18);
    visualizarJogo(idJogo);
    criarMenu(3, opcoes);
    scanf("%d", &escolha);

    switch(escolha){
        case 1:
            adicionarAoCarrinho(idJogo);
            carrinhoMenu(idJogo);
            break;
            
        case 2:
            adicionarAoCarrinho(idJogo);
            break;

        case 3:
            return;
            break;

        default:
            colorirPrintf("[ OPÇÃO INVÁLIDA ]", RED, true);
            system("pause");
            break;
    }
}

void listarJogosMenu(bool buscar) {
    int escolha, idJogo;
    char *opcoes[] = {
        "Visualizar jogo",
        "Voltar"
    };
    
    do {   
        if (buscar) {
            imprimirCabecalho("BUSCAR JOGO", 11);
            buscarJogo();
        } else {
            imprimirCabecalho("LISTAR JOGOS", 12);
            listarJogos();
        }
      
        criarMenu(2, opcoes);
        scanf("%d", &escolha);
        getchar();

        switch(escolha){
            case 1:
                idJogo = escolherJogo();
                visualizarJogoMenu(idJogo);
                break;

            case 2:
                return;
                break;
            
            default:
                colorirPrintf("[ OPÇÃO INVÁLIDA ]", RED, true);
                system("pause");
                break;
        }
    } while (escolha != 2);
}

void comprarJogoMenu() {
    carregarJogos();

    int escolha;
    char *opcoes[] = {
        "Listar jogos",
        "Buscar jogos",
        "Voltar"
    };
    
    do {
        system("cls");
        imprimirCabecalho("COMPRAR JOGOS", 13);
        criarMenu(3, opcoes);
        scanf("%d", &escolha);
        getchar();

        switch(escolha) {
            case 1:
                listarJogosMenu(false);
                break;

            case 2:
                listarJogosMenu(true);
                break;
            
            case 3:
                break;
            
            default:
                colorirPrintf("[ OPÇÃO INVÁLIDA ]", RED, true);
                system("pause");
                break;
        }
    } while(escolha != 3);
}

void visualizarUsuarioMenu() {
    int escolha;
    Jogo novoJogo;

    if (usuarioLogado->tipoDeConta == 'P') {
        char *opcoes[] = {
        "Editar Perfil",
        "Deletar Perfil",
        "Ativar Conta Empresarial",
        "Voltar"
        };

        do {
            system("cls");
            imprimirCabecalho("VISUALIZAR PERFIL", 17);
            criarMenu(4, opcoes);
            scanf("%d", &escolha);
            getchar();

            switch(escolha) {
                case 1:
                    editarUsuarioMenu();
                    break;

                case 2:
                    imprimirCabecalho("DELETAR PERFIL", 14);
                    deletarUsuario();
                    break;

                case 3: 
                    imprimirCabecalho("ATIVAR CONTA EMPRESARIAL", 24);
                    ativarContaEmpresarial();
                    break;

                case 4:
                    break;                    

                default:
                    printf("Opção inválida. Tente novamente.");
                    system("pause");
                    break;
            }
        } while(escolha != 4 && usuarioLogado != NULL); 

    } else { // tipoDeConta == 'E' 
        char *opcoes[] = {
            "Editar Perfil",
            "Deletar Perfil",
            "Visualizar Vendas",
            "Cadastrar Jogo",
            "Voltar"
        };

        do {
            system("cls");
            imprimirCabecalho("VISUALIZAR PERFIL", 17);
            criarMenu(5, opcoes);
            scanf("%d", &escolha);
            getchar();

            switch(escolha) {
                case 1:
                    editarUsuarioMenu();
                    break;

                case 2:
                    imprimirCabecalho("DELETAR PERFIL", 14);
                    deletarUsuario();
                    break;

                case 3: 
                    imprimirCabecalho("LISTAR VENDAS", 13);
                    listarVendas();
                    break;

                case 4:
                    cadastrarJogo(&novoJogo);
                    break;
                
                case 5:
                    break;

                default:
                    colorirPrintf("[ OPÇÃO INVÁLIDA ]", RED, true);
                    system("pause");
                    break;
            }
        } while(escolha != 5 && usuarioLogado != NULL); 
    }
}

void finalizarCompraMenu() {
    imprimirCabecalho("RESUMO DA COMPRA", 16);
    char *opcoes[] = {
        "Finalizar compra",
        "Verificar saldo",
        "Voltar"
    };
    int opcao;
    //listar produtos do carrinho
    criarMenu(3, opcoes);
    do{
        switch(opcao){
            case 1:
                finalizarCompra(totalPagar);
                break;
            case 2:
                printf("SALDO: R$%.2f", usuarioLogado->saldo);
                finalizarCompraMenu();
                break;
            case 3:
                break;
            default:
                colorirPrintf("[ OPÇÃO INVÁLIDA ]", RED, true);
                break;
        }
    } while(opcao != 3);
}

void editarUsuarioMenu() {
    char confirmar, senhaDigitada[32], senhaDigitada2[32];
    Usuario usuarioTemporario = *usuarioLogado; // Copia os dados
    bool alteracoesFeitas = false, loop = true;
    int escolha;
    char *opcoes[] = {
        "Nome Completo",
        "Nome de Usuário",
        "E-Mail",
        "Senha",
        "Telefone",
        "Data de Nascimento",
        "Endereço",
        "Saldo",
        "Confirmar Alterações",
        "Voltar"
    };

    while(loop) {
        imprimirCabecalho("EDITAR PERFIL", 13);
        criarMenu(10, opcoes);
        scanf("%d", &escolha);
        getchar();

        switch(escolha) {
            case 1:
                system("cls");
                printf("\nNOME COMPLETO ATUAL: %s", usuarioTemporario.nomeCompleto);
                printf("\nNOVO NOME COMPLETO: ");
                fgets(usuarioTemporario.nomeCompleto, sizeof(usuarioTemporario.nomeCompleto), stdin);
                usuarioTemporario.nomeCompleto[strcspn(usuarioTemporario.nomeCompleto, "\n")] = 0;
                printf("[NOME COMPLETO ATUALIZADO COM SUCESSO!]\n");
                alteracoesFeitas = true;
                break;

            case 2:
                system("cls");
                printf("\nNOME DE USUARIO ATUAL: %s", usuarioTemporario.nomeUsuario);
                printf("\nNOVO NOME DE USUARIO: ");
                fgets(usuarioTemporario.nomeUsuario, sizeof(usuarioTemporario.nomeUsuario), stdin);
                usuarioTemporario.nomeUsuario[strcspn(usuarioTemporario.nomeUsuario, "\n")] = 0;
                printf("[NOME DE USUARIO ATUALIZADO COM SUCESSO!]\n");
                alteracoesFeitas = true;
                break;

            case 3:
                system("cls");
                printf("\nEMAIL ATUAL: %s", usuarioTemporario.email);
                printf("\nNOVO EMAIL: ");
                fgets(usuarioTemporario.email, sizeof(usuarioTemporario.email), stdin);
                usuarioTemporario.email[strcspn(usuarioTemporario.email, "\n")] = 0;
                printf("[EMAIL ATUALIZADO COM SUCESSO!]\n");
                alteracoesFeitas = true;
                break;

            case 4:
                system("cls");
                printf("\n----- ALTERAR SENHA -----\n");
                printf("SENHA ATUAL: ");
                if(obterSenhaUsuario(usuarioLogado, false)){
                    printf("NOVA SENHA: ");

                    if (obterSenhaUsuario(&usuarioTemporario, true)) {
                        printf("[SENHA ALTERADA COM SUCESSO!]\n");
                        alteracoesFeitas = true;
                    } else {
                        printf("[SENHA NÃO ALTERADA!]\n");
                    }
                } else {
                    printf("[SENHA NÃO ALTERADA!]\n");
                }
                break;

            case 5:
                system("cls");
                printf("\nTELEFONE ATUAL: %s", usuarioTemporario.telefone);
                printf("\nNOVO TELEFONE (ex: 99123456789): ");
                fgets(usuarioTemporario.telefone, sizeof(usuarioTemporario.telefone), stdin);
                usuarioTemporario.telefone[strcspn(usuarioTemporario.telefone, "\n")] = 0;
                printf("[TELEFONE ATUALIZADO COM SUCESSO!]\n");
                alteracoesFeitas = true;
                break;

            case 6:
                system("cls");
                printf("\nDATA DE NASCIMENTO ATUAL: %02d/%02d/%d", usuarioTemporario.dataNascimento.dia, usuarioTemporario.dataNascimento.mes, usuarioTemporario.dataNascimento.ano);
                printf("\nNOVA DATA DE NASCIMENTO (DD/MM/AAAA): ");
                scanf("%d/%d/%d", &usuarioTemporario.dataNascimento.dia, &usuarioTemporario.dataNascimento.mes, &usuarioTemporario.dataNascimento.ano);
                system("pause");
                printf("[DATA DE NASCIMENTO ALTERADA COM SUCESSO!]\n");
                alteracoesFeitas = true;
                break;

            case 7:
                system("cls");
                printf("\n----- EDITAR ENDEREÇO -----\n");
                printf("RUA ATUAL: %s", usuarioTemporario.endereco.rua);
                printf("\nNOVA RUA: ");
                fgets(usuarioTemporario.endereco.rua, sizeof(usuarioTemporario.endereco.rua), stdin);
                usuarioTemporario.endereco.rua[strcspn(usuarioTemporario.endereco.rua, "\n")] = 0;

                printf("NUMERO ATUAL: %s", usuarioTemporario.endereco.numero);
                printf("\nNOVO NUMERO: ");
                fgets(usuarioTemporario.endereco.numero, sizeof(usuarioTemporario.endereco.numero), stdin);
                usuarioTemporario.endereco.numero[strcspn(usuarioTemporario.endereco.numero, "\n")] = 0;

                printf("BAIRRO ATUAL: %s", usuarioTemporario.endereco.bairro);
                printf("\nNOVO BAIRRO: ");
                fgets(usuarioTemporario.endereco.bairro, sizeof(usuarioTemporario.endereco.bairro), stdin);
                usuarioTemporario.endereco.bairro[strcspn(usuarioTemporario.endereco.bairro, "\n")] = 0;

                printf("CEP ATUAL: %s", usuarioTemporario.endereco.cep);
                printf("\nNOVO CEP (Ex: 00000000): ");
                fgets(usuarioTemporario.endereco.cep, sizeof(usuarioTemporario.endereco.cep), stdin);
                usuarioTemporario.endereco.cep[strcspn(usuarioTemporario.endereco.cep, "\n")] = 0;

                printf("CIDADE ATUAL: %s", usuarioTemporario.endereco.cidade);
                printf("\nNOVA CIDADE: ");
                fgets(usuarioTemporario.endereco.cidade, sizeof(usuarioTemporario.endereco.cidade), stdin);
                usuarioTemporario.endereco.cidade[strcspn(usuarioTemporario.endereco.cidade, "\n")] = 0;

                printf("UF ATUAL: %s", usuarioTemporario.endereco.uf);
                printf("\nNOVA UF (Ex: SP): ");
                fgets(usuarioTemporario.endereco.uf, sizeof(usuarioTemporario.endereco.uf), stdin);
                usuarioTemporario.endereco.uf[strcspn(usuarioTemporario.endereco.uf, "\n")] = 0;
                printf("[ENDEREÇO ATUALIZADO COM SUCESSO!]\n");
                alteracoesFeitas = true;
                break;

            case 8:
                system("cls");
                float valorAdicionar; 
                printf("\nSALDO ATUAL: R$ %.2f", usuarioTemporario.saldo);
                printf("\nNOVO SALDO: R$ ");
                scanf("%f", &usuarioTemporario.saldo); 
                system("pause");
                printf("[SALDO ATUALIZADO COM SUCESSO!]\n");
                alteracoesFeitas = true;
                break;

            case 9:
                if (!alteracoesFeitas) {
                    printf("[NENHUMA ALTERACAO FEITA PARA CONFIRMAR!]\n");
                    system("pause");
                    break;
                }

                if(obterSenhaUsuario(usuarioLogado, false)){
                    *usuarioLogado = usuarioTemporario;

                    editarUsuario();
                    alteracoesFeitas = false;
                    system("pause");
                    break;
                } else {
                    printf("[NÃO FOI POSSÍVEL EFETUAR AS ALTERAÇÕES!]\n");
                    system("pause");    
                }
            
            case 10:
                if(!alteracoesFeitas){
                    printf("\nNENHUMA ALTERAÇÃO FEITA. VOLTANDO...");
                    system("pause");
                    loop = false;
                    return;
                }
                printf("\nCONFIRMAÇÃO\nQUER MESMO VOLTAR? (S/N)\n (TODAS AS ALTERAÇÕES NÃO SALVAS SERÃO PERDIDAS!)\n> ");
                scanf(" %c", &confirmar);
                getchar();
                if(toupper(confirmar) == 'S'){ 
                    printf("\nVOLTANDO...");
                    loop = false;
                    return;
                } else {
                    printf("\nVOLTANDO AO MENU DE EDIÇÃO...\n");
                    break; 
                }
            default:
                colorirPrintf("[ OPÇÃO INVÁLIDA ]", RED, true);
                system("pause");
                break;
        }
    }
}
