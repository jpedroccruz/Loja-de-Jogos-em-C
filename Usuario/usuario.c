#include <stdio.h>
#include <string.h>   
#include <stdlib.h>
#include <stdbool.h>   
#include <windows.h>
#include <conio.h>
#include <ctype.h>
#include "../Menu/menu.h"  
#include "../Usuario/usuario.h"
#include "../varglobais.h"
#include "../Jogo/jogo.h"
#include "../Utils/utils.h"

#define TAMANHO_LINHA 512

int gerarProximoId(char nomeArquivo[]) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        return 1;
    }

    char linha[256];
    int ultimoId = -1;
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        char *idStr = strtok(linha, ";"); 
        if (idStr != NULL) {
            ultimoId = atoi(idStr);
        }
    }
    fclose(arquivo);
    return ultimoId + 1;
}

bool autenticarSenha(char senha [], char usuario[]){
    if (usuarioLogado != NULL) {
        // Se já há um usuário logado, verifica a senha dele
        if (strcmp(senha, usuarioLogado->senha) == 0) {
            return true;
        } else {
            return false;
        }
    } else {
        FILE *arquivo = fopen("DB/usuarios.txt", "r");
        
        if (arquivo == NULL) {
            colorirPrintf("[ ERRO AO ABRIR ARQUIVO PARA LEITURA OU NENHUM USUARIO CADASTRADO ]", RED, true);
            system("pause");
            return false;
        }     

        char linha[TAMANHO_LINHA];
        // Lê linha por linha do arquivo
        while (fgets(linha, sizeof(linha), arquivo) != NULL) {
            // Remove a quebra de linha se existir
            linha[strcspn(linha, "\n")] = 0;

            char linhaCopia[TAMANHO_LINHA];
            strcpy(linhaCopia, linha);

            // Separa os registros usando strtok
            // Não precisamos de todos os tokens para autenticar a senha, apenas a senhaLida
            char *idStr = strtok(linhaCopia, ";");
            char *nomeCompletoLido = strtok(NULL, ";");
            char *nomeUsuarioLido = strtok(NULL, ";");
            char *emailLido = strtok(NULL, ";");
            char *senhaLida = strtok(NULL, ";");

            // Verifica se a senha lida corresponde à senha fornecida
            if (strcmp(usuario, nomeUsuarioLido) == 0 && strcmp(senha, senhaLida) == 0) {
                fclose(arquivo); // Fecha o arquivo antes de retornar
                return true; // Senha encontrada e corresponde
            }
        }
        fclose(arquivo); // Fecha o arquivo após ler todas as linhas
        return false; // Senha não encontrada no arquivo
    }
}

bool obterSenhaUsuario(Usuario *usuario, bool confirmarSenha) {
    char senha2[32]; //  confirmação da senha
    char senhaDigitada[32];
    int tentativasRestantes = 3;

    do {
        printf("\nSenha: ");
        int k = 0;
        char digito;
        // Loop para ler a senha principal
        while (1) {
            digito = getch();
            if (digito == 13) // Tecla Enter (ASCII 13)
                break;
            if (digito == 8 && k > 0) { // Tecla Backspace (ASCII 8)
                printf("\b \b");
                k--;
            } else if (digito != 8 && k < sizeof(senhaDigitada) - 1) { // Garante que não é Backspace e há espaço
                senhaDigitada[k++] = digito;
                printf("*");
            }
        }
        senhaDigitada[k] = '\0'; // Finaliza a string da senha com nulo
        printf("\n");

        if (confirmarSenha) {
            printf("Confirmar Senha: ");
            k = 0; // Reinicia o índice para a segunda senha
            // Loop para ler a confirmação da senha
            while (1) {
                digito = getch();
                if (digito == 13) // Enter
                    break;
                if (digito == 8 && k > 0) { // Backspace
                    printf("\b \b");
                    k--;
                } else if (digito != 8 && k < sizeof(senha2) - 1) {
                    senha2[k++] = digito;
                    printf("*");
                }
            }
            senha2[k] = '\0';
            printf("\n");

            if (strcmp(senhaDigitada, senha2) == 0) { 
                strcpy(usuario->senha, senhaDigitada); 
                return true; // Senhas coincidem, retorna true
            } else {
                colorirPrintf("[ AS SENHAS NÃO SÃO IGUAIS ]", RED, true);
                system("pause");
            }
        } else {
            // Se não precisa confirmar, autentica a senha digitada
            if (autenticarSenha(senhaDigitada, usuario->nomeUsuario)) {
                return true; // Senha correta
            } else {
                colorirPrintf("[ SENHA INCORRETA ]", RED, true);
                tentativasRestantes--;
                if (tentativasRestantes > 0) {
                    printf("Tentativas restantes: %d\n", tentativasRestantes);
                    system("pause"); // Pausa para o usuário ver a mensagem
                }
            }
        }
    } while (tentativasRestantes > 0 && ((confirmarSenha && strcmp(senhaDigitada, senha2) != 0) || 
            (!confirmarSenha && !autenticarSenha(senhaDigitada, usuario->nomeUsuario))));

    // Se saiu do loop, significa que as tentativas acabaram ou a autenticação falhou
    return false;
}

void cadastrarUsuario(Usuario *usuario) {
    imprimirCabecalho("DADOS PESSOAIS", 14);

    FILE *arquivo;
    char senha2[32]; 

    usuario->id = gerarProximoId("DB/usuarios.txt"); // Atribui um novo ID único

    printf("\n");

    validarCampo(usuario->nomeCompleto, sizeof(usuario->nomeCompleto), "Nome Completo: ", 1);
    
    bool encontrado;
    
    do{
        printf("Nome de Usuario: ");
        fgets(usuario->nomeUsuario, sizeof(usuario->nomeUsuario), stdin);
        usuario->nomeUsuario[strcspn(usuario->nomeUsuario, "\n")] = 0;
        
        for (int i = 0; i < strlen(usuario->nomeUsuario); i++) {
            usuario->nomeUsuario[i] = toupper(usuario->nomeUsuario[i]);
        }

        FILE *arquivo = fopen("DB/usuarios.txt", "r");
        char linha[TAMANHO_LINHA];
        encontrado = false;
        
        while (fgets(linha, sizeof(linha), arquivo) != NULL) {
            linha[strcspn(linha, "\n")] = 0;
            char *idStr = strtok(linha, ";");
    
            char *nomeCompletoLido = strtok(NULL, ";"); // continua de onde parou o ponteiro
            char *nomeUsuarioLido = strtok(NULL, ";");

            if(strcmp(nomeUsuarioLido, usuario->nomeUsuario) == 0){
                encontrado = true;
                colorirPrintf("[ ESSE USUÁRIO JÁ EXISTE ]\n", RED, true);
            }
        }
        
        fclose(arquivo);
        
    } while(encontrado == true);


    validarCampo(usuario->email, sizeof(usuario->email), "Email: ", 3);
    validarCampo(usuario->telefone, sizeof(usuario->telefone), "Telefone (EX: 99123456789): ", 2);

    printf("Data de Nascimento (DD/MM/AAAA): ");
    scanf("%d/%d/%d", &usuario->dataNascimento.dia, &usuario->dataNascimento.mes, &usuario->dataNascimento.ano);
    getchar();

    imprimirCabecalho("ENDEREÇO", 8);

    validarCampo(usuario->endereco.rua, sizeof(usuario->endereco.rua), "\nRua: ", 1);
    validarCampo(usuario->endereco.numero, sizeof(usuario->endereco.numero), "Número: ", 2);
    validarCampo(usuario->endereco.bairro, sizeof(usuario->endereco.bairro), "Bairro: ", 1);
    validarCampo(usuario->endereco.cep, sizeof(usuario->endereco.cep), "CEP (Ex: 00000000): ", 2);
    validarCampo(usuario->endereco.cidade, sizeof(usuario->endereco.cidade), "Cidade: ", 1);
    validarCampo(usuario->endereco.uf, sizeof(usuario->endereco.uf), "UF (EX: SP): ", 1);

    usuario->saldo = 0.0f; // Saldo inicial

    if (obterSenhaUsuario(usuario, true)) { 
        arquivo = fopen("DB/usuarios.txt", "a");

        if (arquivo == NULL) {
            colorirPrintf("[ ERRO AO ABRIR ARQUIVO PARA ESCRITA ]", RED, true);
            return; 
        }

        usuario->tipoDeConta = 'P'; // Define o tipo de conta padrão como 'P' (Pessoal)

        // fprintf: Escreve os dados do usuário no arquivo, separados por ";"
        // Formato: ID;Nome;NomeUsuario;Email;Senha;Telefone;DataNasc;TipoConta;Saldo;Rua;Numero;Bairro;CEP;Cidade;UF\n
        fprintf(arquivo, "%d;%s;%s;%s;%s;%s;%02d/%02d/%d;%c;%.2f;%s;%s;%s;%s;%s;%s\n",
                usuario->id,
                usuario->nomeCompleto,
                usuario->nomeUsuario,
                usuario->email,
                usuario->senha, 
                usuario->telefone,
                usuario->dataNascimento.dia, usuario->dataNascimento.mes, usuario->dataNascimento.ano,
                usuario->tipoDeConta, 
                usuario->saldo,
                usuario->endereco.rua,
                usuario->endereco.numero,
                usuario->endereco.bairro,
                usuario->endereco.cep,
                usuario->endereco.cidade,
                usuario->endereco.uf
        );

        fclose(arquivo); 

        colorirPrintf("[ USUÁRIO CADASTRADO COM SUCESSO ]", GREEN, true);
        system("pause");
    }
}

Usuario* autenticarUsuario() {
    imprimirCabecalho("ENTRAR", 6);

    char nomeUsuarioDigitado[31]; 
    char senhaDigitada[32];       

    printf("\nNome de Usuario: ");
    fgets(nomeUsuarioDigitado, sizeof(nomeUsuarioDigitado), stdin);
    nomeUsuarioDigitado[strcspn(nomeUsuarioDigitado, "\n")] = 0;

    for (int i = 0; i < strlen(nomeUsuarioDigitado); i++) {
        nomeUsuarioDigitado[i] = toupper(nomeUsuarioDigitado[i]);
    }

    printf("Senha: ");
    int k = 0;
    char c_pass;
    while (1) {
        c_pass = getch();
        if (c_pass == 13) // Enter
            break;
        if (c_pass == 8 && k > 0) { // Backspace
            printf("\b \b");
            k--;
        } else if (c_pass != 8 && k < sizeof(senhaDigitada) - 1) { // Evita overflow e Backspace
            senhaDigitada[k++] = c_pass;
            printf("*");
        }
    }
    senhaDigitada[k] = '\0'; // Finaliza a string
    printf("\n");

    // 2. Abrir e Ler o Arquivo de Usuários
    FILE *arquivo = fopen("DB/usuarios.txt", "r");
    if (arquivo == NULL) {
        colorirPrintf("[ ERRO AO ABRIR ARQUIVO PARA LEITURA OU NENHUM USUÁRIO CADASTRADO ]", RED, true);
        
        if (usuarioLogado != NULL) {
            free(usuarioLogado); // Libera memória se algo estava alocado antes
            usuarioLogado = NULL;
        }

        return NULL; // Indica falha na autenticação
    }

    char linha[TAMANHO_LINHA];
    bool autenticado = false;

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        char linhaCopia[TAMANHO_LINHA];
        strcpy(linhaCopia, linha);
        linhaCopia[strcspn(linhaCopia, "\n")] = 0;

        char *idStr = strtok(linhaCopia, ";");
        char *nomeCompletoLido = strtok(NULL, ";"); 
        char *nomeUsuarioLido = strtok(NULL, ";");
        char *emailLido = strtok(NULL, ";");
        char *senhaLida = strtok(NULL, ";");
        char *telefoneLido = strtok(NULL, ";");
        char *dataNascimentoLida = strtok(NULL, ";");
        char *tipoContaLido = strtok(NULL, ";");
        char *saldoLido = strtok(NULL, ";");
        char *ruaLido = strtok(NULL, ";");
        char *numeroLido = strtok(NULL, ";");
        char *bairroLido = strtok(NULL, ";");
        char *cepLido = strtok(NULL, ";");
        char *cidadeLido = strtok(NULL, ";");
        char *ufLido = strtok(NULL, ";");

        // 4. Lógica de Sucesso e Falha
        if (idStr != NULL && nomeCompletoLido != NULL && nomeUsuarioLido != NULL &&
            emailLido != NULL && senhaLida != NULL && telefoneLido != NULL &&
            dataNascimentoLida != NULL && tipoContaLido != NULL && saldoLido != NULL && 
            ruaLido != NULL && numeroLido != NULL && bairroLido != NULL &&
            cepLido != NULL && cidadeLido != NULL && ufLido != NULL){
            if (strcmp(nomeUsuarioLido, nomeUsuarioDigitado) == 0 && strcmp(senhaLida, senhaDigitada) == 0) {
                autenticado = true;

                // 1. Libera qualquer usuário logado anteriormente (se houver)
                if (usuarioLogado != NULL) {
                    free(usuarioLogado);
                }

                // 2. Aloca memória para o NOVO usuário logado
                usuarioLogado = (Usuario*) malloc(sizeof(Usuario));
                if (usuarioLogado == NULL) {
                    colorirPrintf("[ FALHA NA ALOCAÇÃO DE MEMÓRIA PARA O USUÁRIO LOGADO ]", RED, true);
                    system("pause");
                    fclose(arquivo);
                    return NULL;
                }

                // 3. Popula a struct apontada por usuarioLogado com os dados lidos
                usuarioLogado->id = atoi(idStr);
                strcpy(usuarioLogado->nomeCompleto, nomeCompletoLido);
                strcpy(usuarioLogado->nomeUsuario, nomeUsuarioLido);
                strcpy(usuarioLogado->email, emailLido);
                strcpy(usuarioLogado->senha, senhaLida);
                strcpy(usuarioLogado->telefone, telefoneLido);
                sscanf(dataNascimentoLida, "%d/%d/%d", &usuarioLogado->dataNascimento.dia,
                       &usuarioLogado->dataNascimento.mes, &usuarioLogado->dataNascimento.ano);
                usuarioLogado->tipoDeConta = tipoContaLido[0];
                usuarioLogado->saldo = atof(saldoLido);
                strcpy(usuarioLogado->endereco.rua, ruaLido);
                strcpy(usuarioLogado->endereco.numero, numeroLido);
                strcpy(usuarioLogado->endereco.bairro, bairroLido);
                strcpy(usuarioLogado->endereco.cep, cepLido);
                strcpy(usuarioLogado->endereco.cidade, cidadeLido);
                strcpy(usuarioLogado->endereco.uf, ufLido);

                break;
            }
        }
    }
    
    fclose(arquivo);

    if (autenticado) {
        char boasVindas[100];
        sprintf(boasVindas, "[ BEM-VINDO (A), %s ]", usuarioLogado->nomeCompleto);
        colorirPrintf(boasVindas, GREEN, true);
        system("pause");

        return usuarioLogado; // Retorna o ponteiro global (que agora está preenchido)
    } else {
        colorirPrintf("[ USUÁRIO OU SENHA INVÁLIDOS ]", RED, true);
        system("pause");

        // Se não autenticou, garanta que o ponteiro global esteja NULL
        if (usuarioLogado != NULL) {
            free(usuarioLogado);
            usuarioLogado = NULL;
        }

        return NULL; // Indica falha na autenticação
    }
}

void deletarUsuario() {
    int escolha;

    printf("\nCERTEZA QUE QUER DELETAR PERMANENTEMENTE SEU USUÁRIO?\n1 - SIM\n2 - NÃO\n> ");
    scanf("%d", &escolha);

    if(escolha == 1){
        if(obterSenhaUsuario(usuarioLogado, false)){
            FILE* arquivoUsuariosOriginal = fopen("DB/usuarios.txt", "r");
            FILE* arquivoUsuariosTemp = fopen("DB/usuariosTemp.txt", "w");

            FILE* arquivoCarrinhoOriginal = fopen("DB/carrinho.txt", "r"); 
            FILE* arquivoCarrinhoTemp  = fopen("DB/carrinhoTemp.txt", "w");
            
            if(arquivoUsuariosOriginal == NULL){
                colorirPrintf("[ ERRO AO ABRIR O ARQUIVO 'usuarios.txt' PARA LEITURA ]", RED, true);
                system("pause");
                return;
            }

            if(arquivoUsuariosTemp == NULL){
                colorirPrintf("[ ERRO AO ABRIR O ARQUIVO 'usuariosTemp.txt' PARA LEITURA ]", RED, true);
                system("pause");
                return;
            }

            if(arquivoCarrinhoOriginal == NULL){
                colorirPrintf("[ ERRO AO ABRIR O ARQUIVO 'carrinho.txt' PARA LEITURA ]", RED, true);
                system("pause");
                return;
            }

            if(arquivoCarrinhoTemp == NULL){
                colorirPrintf("[ ERRO AO ABRIR O ARQUIVO 'carrinhoTemp.txt' PARA LEITURA ]", RED, true);
                system("pause");
                return;
            }

            char linhaOriginal[TAMANHO_LINHA];
            char linhaTemp[TAMANHO_LINHA];
            // --- Processamento de DB/usuarios.txt ---
            while (fgets(linhaOriginal, sizeof(linhaOriginal), arquivoUsuariosOriginal) != NULL) {
                linhaOriginal[strcspn(linhaOriginal, "\n")] = 0; 
                strcpy(linhaTemp, linhaOriginal);

                int idLido = atoi(strtok(linhaTemp, ";"));
                if (idLido != usuarioLogado->id) {
                    fprintf(arquivoUsuariosTemp, "%s\n", linhaOriginal); 
                }        
            }

            fclose(arquivoUsuariosOriginal);
            fclose(arquivoUsuariosTemp);

            // Substitui o original pelo novo arquivo
            remove("DB/usuarios.txt");
            rename("DB/usuariosTemp.txt", "DB/usuarios.txt");

            // --- Processamento de DB/carrinho.txt ---
            while (fgets(linhaOriginal, sizeof(linhaOriginal), arquivoCarrinhoOriginal) != NULL) {
                linhaOriginal[strcspn(linhaOriginal, "\n")] = 0; 
                strcpy(linhaTemp, linhaOriginal);
                
                int idCarrinhoLido = atoi(strtok(linhaTemp, ";"));
                int idUsuarioLido = atoi(strtok(NULL, ";"));

                if (idUsuarioLido != usuarioLogado->id) {
                    fprintf(arquivoCarrinhoTemp, "%s\n", linhaOriginal); 
                }
            }

            fclose(arquivoCarrinhoOriginal);
            fclose(arquivoCarrinhoTemp);

            // Substitui o original pelo novo arquivo
            remove("DB/carrinho.txt");
            rename("DB/carrinhoTemp.txt", "DB/carrinho.txt");

            colorirPrintf("[ USUÁRIO REMOVIDO COM SUCESSO ]", GREEN, true);
            system("pause");

            usuarioLogado = NULL;
        } else {
            colorirPrintf("[ NÃO FOI POSSÍVEL EXCLUIR ESSA CONTA ]", RED, true);
            system("pause");
        }
    } else {
        return;
    }
}

void adicionarAoCarrinho(int idJogo) {
    Carrinho carrinho;
    
    carrinho.idJogo = idJogo;
    carrinho.idLogado = usuarioLogado->id;

    FILE *arquivo;
    arquivo = fopen("DB/carrinho.txt", "r");

    if (arquivo == NULL) {
        colorirPrintf("[ ERRO AO ABRIR O ARQUIVO 'carrinho.txt' PARA LEITURA ]", RED, true);
        system("pause");
        return;
    }

    char linha[256];
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        linha[strcspn(linha, "\n")] = 0;

        int idCarrinho = atoi(strtok(linha, ";"));
        int idUsuario = atoi(strtok(NULL, ";"));
        int idJogo = atoi(strtok(NULL, ";"));
        int qtdJogo = atoi(strtok(NULL, ";"));

        if (idUsuario == carrinho.idLogado && idJogo == carrinho.idJogo) {
            qtdJogo++;
            carrinho.qtdJogo = qtdJogo;
            qtdJogosCarrinho++;
            break;
        }
    }
    
    fclose(arquivo);

    if (carrinho.qtdJogo > 1) {
        FILE *temporario;
        temporario = fopen("DB/temp.txt", "w");
        arquivo = fopen("DB/carrinho.txt", "r");

        if (temporario == NULL) {
            colorirPrintf("[ ERRO AO ABRIR O ARQUIVO 'temp.txt' PARA ESCRITA ]", RED, true);
            system("pause");
            return;
        }

        if (arquivo == NULL) {
            colorirPrintf("[ ERRO AO ABRIR O ARQUIVO 'temp.txt' PARA LEITURA ]", RED, true);
            system("pause");
            return;
        }

        char linha[256];
        while (fgets(linha, sizeof(linha), arquivo) != NULL) {
            linha[strcspn(linha, "\n")] = 0;

            int idCarrinho = atoi(strtok(linha, ";"));
            int idUsuario = atoi(strtok(NULL, ";"));
            int idJogo = atoi(strtok(NULL, ";"));
            int qtdJogo = atoi(strtok(NULL, ";"));

            if (idUsuario == carrinho.idLogado && idJogo == carrinho.idJogo) {
                fprintf(temporario, "%d;%d;%d;%d\n",
                    idCarrinho, 
                    idUsuario,
                    idJogo, 
                    carrinho.qtdJogo
                );
            } else {
                fprintf(temporario, "%d;%d;%d;%d\n",
                    idCarrinho, 
                    idUsuario,
                    idJogo, 
                    qtdJogo
                );
            }
        }
        
        fclose(temporario);
        fclose(arquivo);

        remove("DB/carrinho.txt");
        rename("DB/temp.txt", "DB/carrinho.txt");
    }
    else {
        carrinho.id = gerarProximoId("DB/carrinho.txt");
        carrinho.idJogo = idJogo;
        carrinho.idLogado = usuarioLogado->id;
        carrinho.qtdJogo = 1;

        arquivo = fopen("DB/carrinho.txt", "a");

        if (arquivo == NULL) {
            colorirPrintf("[ ERRO AO ABRIR O ARQUIVO 'carrinho.txt' PARA ESCRITA ]", RED, true);
            system("pause");
            return;
        }

        fprintf(arquivo, "%d;%d;%d;%d\n",
            carrinho.id, 
            carrinho.idLogado, 
            carrinho.idJogo, 
            carrinho.qtdJogo
        );

        qtdJogosCarrinho++;
        
        fclose(arquivo);
    }
}

void finalizarCompra() {
    if(*totalPagar <= usuarioLogado->saldo){
        usuarioLogado->saldo = usuarioLogado->saldo - *totalPagar;
        editarUsuario();
        
        FILE* arquivoCarrinhoOriginal = fopen("DB/carrinho.txt", "r"); 
        FILE* arquivoCarrinhoTemp  = fopen("DB/carrinhoTemp.txt", "w");
        char linhaOriginal[TAMANHO_LINHA];
        char linhaTemp[TAMANHO_LINHA];
        while (fgets(linhaOriginal, sizeof(linhaOriginal), arquivoCarrinhoOriginal) != NULL) {
            linhaOriginal[strcspn(linhaOriginal, "\n")] = 0; 
            strcpy(linhaTemp, linhaOriginal);
            
            int idCarrinhoLido = atoi(strtok(linhaTemp, ";"));
            int idUsuarioLido = atoi(strtok(NULL, ";"));

            if (idUsuarioLido != usuarioLogado->id) {
                fprintf(arquivoCarrinhoTemp, "%s\n", linhaOriginal); 
            }
        }

        fclose(arquivoCarrinhoOriginal);
        fclose(arquivoCarrinhoTemp);
        remove("DB/carrinho.txt");
        rename("DB/carrinhoTemp.txt", "DB/carrinho.txt");
        
        colorirPrintf("[ COMPRA CONCLUÍDA COM SUCESSO ]", GREEN, true);
        system("pause");
        qtdJogosCarrinho = 0;
        return;
    }
    else{
        printf("| Não foi possível concluir a compra, pois está sem saldo suficiente.\n");
        system("pause");
        return;
    }
}

void editarCarrinho(int idJogo) {
    int novaQuantidade;

    Carrinho carrinho;

    carrinho.idJogo = idJogo;

    do {
        imprimirCabecalho("EDITAR QUANTIDADE", 17);
        listarJogosCarrinho(idJogo, true);
        colorirPrintf("========================================", MAGENTA, true);
        printf("| Insira a nova quantidade desse jogo: ");
        scanf("%d", &novaQuantidade);
    } while (novaQuantidade <= 0);

    FILE *arquivo = fopen("DB/carrinho.txt", "r");
    FILE *temp = fopen("DB/temp.txt", "w");

    char linha[256];
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        linha[strcspn(linha, "\n")] = 0;

        int idCarrinho = atoi(strtok(linha, ";"));
        int idUsuario = atoi(strtok(NULL, ";"));
        int idJogo = atoi(strtok(NULL, ";"));
        int qtdJogo = atoi(strtok(NULL, ";"));

        if (idJogo != carrinho.idJogo) {
            fprintf(temp, "%d;%d;%d;%d\n", 
                idCarrinho,
                idUsuario,
                idJogo,
                qtdJogo
            );
        } else {
            fprintf(temp, "%d;%d;%d;%d\n", 
                idCarrinho,
                idUsuario,
                idJogo,
                novaQuantidade
            );
        }
    }

    fclose(temp);
    fclose(arquivo);

    remove("DB/carrinho.txt");
    rename("DB/temp.txt", "DB/carrinho.txt");
}

void deletarJogoCarrinho(int idJogo) {
    int opcao;
    char *opcoes[] = {
        "Confirmar",
        "Cancelar",
    };
     
    do {
        imprimirCabecalho("REMOVER DO CARRINHO", 19);
        listarJogosCarrinho(idJogo, true);
        criarMenu(2, opcoes);
        scanf("%d", &opcao);
    } while (opcao != 1 && opcao != 2);
    
    if (opcao == 2) return;

    Carrinho carrinho;

    carrinho.id = idJogo;

    FILE *arquivo = fopen("DB/carrinho.txt", "r");
    FILE *temp = fopen("DB/temp.txt", "w");

    char linha[256];
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        linha[strcspn(linha, "\n")] = 0;

        int idCarrinho = atoi(strtok(linha, ";"));
        int idUsuario = atoi(strtok(NULL, ";"));
        int idJogo = atoi(strtok(NULL, ";"));
        int qtdJogo = atoi(strtok(NULL, ";"));

        if (idJogo != carrinho.id) {
            fprintf(temp, "%d;%d;%d;%d\n", 
                idCarrinho,
                idUsuario,
                idJogo,
                qtdJogo
            );
        }
    }

    fclose(temp);
    fclose(arquivo);

    remove("DB/carrinho.txt");
    rename("DB/temp.txt", "DB/carrinho.txt");
}

bool editarUsuario() {
    FILE* arquivoUsuariosOriginal = fopen("DB/usuarios.txt", "r"); //armazena os usuários antigos
    FILE* arquivoUsuariosTemp = fopen("DB/usuariosTemp.txt", "w"); //armazena os usuários atualizados

    if(arquivoUsuariosOriginal == NULL || arquivoUsuariosTemp == NULL){
        colorirPrintf("[ ERRO AO ABRIR O ARQUIVO PARA LEITURA OU ESCRITA ]", RED, true);
        system("pause");

        if (arquivoUsuariosOriginal) fclose(arquivoUsuariosOriginal);
        if (arquivoUsuariosTemp) fclose(arquivoUsuariosTemp);
        return false;
    }

    char linhaArquivoOriginal[TAMANHO_LINHA];

    //laço de repetição lendo linha a linha
    while (fgets(linhaArquivoOriginal, sizeof(linhaArquivoOriginal), arquivoUsuariosOriginal) != NULL) {
        linhaArquivoOriginal[strcspn(linhaArquivoOriginal, "\n")] = 0;
        char linhaArquivoTemp[TAMANHO_LINHA];
        strcpy(linhaArquivoTemp, linhaArquivoOriginal);

        // Pega o ID (1º campo)
        int idUsuario = atoi(strtok(linhaArquivoTemp, ";"));

        if (idUsuario == usuarioLogado->id) {
            fprintf(arquivoUsuariosTemp, "%d;%s;%s;%s;%s;%s;%02d/%02d/%d;%c;%.2f;%s;%s;%s;%s;%s;%s\n",
            usuarioLogado->id,
            usuarioLogado->nomeCompleto,
            usuarioLogado->nomeUsuario,
            usuarioLogado->email,
            usuarioLogado->senha, 
            usuarioLogado->telefone,
            usuarioLogado->dataNascimento.dia, usuarioLogado->dataNascimento.mes, usuarioLogado->dataNascimento.ano,
            usuarioLogado->tipoDeConta, 
            usuarioLogado->saldo,
            usuarioLogado->endereco.rua,
            usuarioLogado->endereco.numero,
            usuarioLogado->endereco.bairro,
            usuarioLogado->endereco.cep,
            usuarioLogado->endereco.cidade,
            usuarioLogado->endereco.uf);
        }else{
            fprintf(arquivoUsuariosTemp, "%s\n", linhaArquivoOriginal); // escreve linha no novo arquivo
        }
    
    }

    fclose(arquivoUsuariosOriginal);
    fclose(arquivoUsuariosTemp);

    remove("DB/usuarios.txt");
    rename("DB/usuariosTemp.txt", "DB/usuarios.txt");

    return true;
}

void ativarContaEmpresarial() {
    if (usuarioLogado == NULL) {
        colorirPrintf("[ NENHUM USUÁRIO LOGADO ]", RED, true);
        system("pause");
        return;
    }

    if (usuarioLogado->tipoDeConta == 'E') {
        colorirPrintf("[ SUA CONTA JÁ É EMRPESARIAL ]", YELLOW, true);
        system("pause"); 
        return;
    }

    if(obterSenhaUsuario(usuarioLogado, false)){
        usuarioLogado->tipoDeConta = 'E';

        if (editarUsuario()) {
            colorirPrintf("[ CONTA ALTERADA PARA EMPRESARIAL COM SUCESSO ]", GREEN, true);
        } else {
            colorirPrintf("[ ERRO AO ATIVAR CONTA EMPRESARIAL ]", RED, true);
        }
    } else {
        colorirPrintf("[ NÃO FOI POSSÍVEL ATIVAR A CONTA EMPRESARIAL ]", RED, true);        
    }
    
    system("pause");
}
