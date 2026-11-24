#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "../varglobais.h"
#include "../Menu/menu.h" 
#include "jogo.h"
#include "../Utils/utils.h"

int qtdJogosLida = 0;
float total = 0;
int qtdJogosCarrinhoLida = 0;

Jogo jogosDisp[100];

void mostrarJogo(Jogo *jogo) {
  printf("\nID: ..................... %d\n", jogo->id);
  printf("Nome: ................... %s\n", jogo->nome);
  printf("Vendedor: ............... %s\n", jogo->nomeVendedor);
  printf("Preço: .................. R$ %.2f\n", jogo->preco);
  printf("Estoque: ................ %d\n", jogo->estoque);
}

void listarJogos() {
	for (int i = 0; i < *qtdJogos; i++) {
		mostrarJogo(jogos[i]);
	}
}

void mostrarJogoCarrinho(Jogo *jogo, int qtdJogo) {
  printf("\nID: ..................... %d\n", jogo->id);
  printf("Nome: ................... %s\n", jogo->nome);
  printf("Vendedor: ............... %s\n", jogo->nomeVendedor);
  printf("Preço: .................. R$ %.2f\n", jogo->preco);
  printf("Quantidade: ............. %d\n", qtdJogo);
}

void listarJogosCarrinho(int idJogoUnico, bool umJogo) {
	carregarJogos();

	FILE *arquivo = fopen("DB/carrinho.txt", "r");
	total = 0;
	char menssagem[100];
	
	char linha[256];
	while (fgets(linha, sizeof(linha), arquivo) != NULL) {
		linha[strcspn(linha, "\n")] = 0;
		
		int idCarrinho = atoi(strtok(linha, ";"));
		
		int idUsuario = atoi(strtok(NULL, ";"));
		int idJogo = atoi(strtok(NULL, ";"));
		int qtdJogo = atoi(strtok(NULL, ";"));
		
		int idComparado = umJogo ? idJogoUnico : idJogo;
		
		if (idUsuario == usuarioLogado->id && idComparado == idJogo) {
			for (int i = 0; i < *qtdJogos; i++) {
				if (idComparado == jogos[i]->id) {
					mostrarJogoCarrinho(jogos[i], qtdJogo);
					total += jogos[i]->preco * qtdJogo;
					
					if (umJogo) {
						fclose(arquivo);
						return;
					}
				}
			}
		}
	}
	
	totalPagar = &total;
	fclose(arquivo);
	
	if (!umJogo) {
		sprintf(menssagem, "Total: R$ %.2f", total);
		colorirPrintf(menssagem, BLUE, true);
	}
}

void buscarJogo() {
	char nomeJogo[30];

	printf("\n| Insira o nome do jogo > ");
	scanf("%[^\n]s", nomeJogo);
	getchar();

	for (int i = 0; i < *qtdJogos; i++) {
		if (strcmp(nomeJogo, jogos[i]->nome) == 0) {
			mostrarJogo(jogos[i]);
		}
	}
} 

void visualizarJogo(int idJogo) {
	for (int i = 0; i < *qtdJogos; i++) {
		if (idJogo == jogos[i]->id) {
			printf("\nID: ..................... %05d\n", jogos[i]->id);
			printf("Vendedor: ............... %s\n", jogos[i]->nomeVendedor);
			printf("Nome: ................... %s\n", jogos[i]->nome);
			printf("Preço: .................. R$ %.2f\n", jogos[i]->preco);
			printf("Gênero: ................. %s\n", jogos[i]->genero);
			printf("Desenvolvedora: ......... %s\n", jogos[i]->desenvolvedora);
			printf("Estoque: ................ %d\n", jogos[i]->estoque);
			printf("Data de lançamento: ..... %02d/%02d/%d\n", jogos[i]->dataLancamento.dia, jogos[i]->dataLancamento.mes, jogos[i]->dataLancamento.ano);
			printf("Descrição: .............. %s\n\n", jogos[i]->descricao);
		}
	}
}

int escolherJogo() {
	for (int i = 0; i < 10; i++) {
		jogos[i]->nome;
	}

	int id, i;
	printf("| Digite o ID do jogo desejado > ");
	scanf("%d", &id);
  getchar();
	
	printf("%d", id);

	for (int i = 0; i < *qtdJogos; i++) {
		if (id == jogos[i]->id) {
			return id;
		}
	}
}

void carregarJogos() {
	FILE *arquivo = fopen("DB/jogos.txt", "r");

	if (arquivo == NULL) {
		colorirPrintf("[ ERRO AO ABRIR O ARQUIVO 'jogos.txt' PARA LEITURA ]", RED, true);
		system("pause");
		return;
	}

	char linha[256]; 
	qtdJogosLida = 0;

	while (fgets(linha, sizeof(linha), arquivo) != NULL) {
		char copiaLinha[256]; 
		strcpy(copiaLinha, linha);
		copiaLinha[strcspn(copiaLinha, "\n")] = 0; 

		sscanf(linha, "%d;%[^;];%[^;];%[^;];%[^;];%[^;];%d/%d/%d;%f;%d", 
			&jogosDisp[qtdJogosLida].id,
			jogosDisp[qtdJogosLida].nomeVendedor,
			jogosDisp[qtdJogosLida].nome,
			jogosDisp[qtdJogosLida].genero,
			jogosDisp[qtdJogosLida].descricao,
			jogosDisp[qtdJogosLida].desenvolvedora,
			&jogosDisp[qtdJogosLida].dataLancamento.dia,
			&jogosDisp[qtdJogosLida].dataLancamento.mes,
			&jogosDisp[qtdJogosLida].dataLancamento.ano,
			&jogosDisp[qtdJogosLida].preco,
			&jogosDisp[qtdJogosLida].estoque
		);

		jogos[qtdJogosLida] = &jogosDisp[qtdJogosLida];
		qtdJogosLida++;
	}

	qtdJogos = &qtdJogosLida;
	fclose(arquivo);
}

void carregarQtdJogos(){
	FILE *arquivo = fopen("DB/carrinho.txt", "r");

	if (arquivo == NULL) {
		colorirPrintf("[ ERRO AO ABRIR O ARQUIVO 'carrinho.txt' PARA LEITURA ]", RED, true);
		system("pause");
		return;
	}

	char linha[256]; 
	qtdJogosCarrinhoLida = 0;

	while (fgets(linha, sizeof(linha), arquivo) != NULL) {
		linha[strcspn(linha, "\n")] = 0; 

		int idCarrinho = atoi(strtok(linha, ";"));
		int idUsuario = atoi(strtok(NULL, ";"));
		int idJogo = atoi(strtok(NULL, ";"));
		int qtdJogo = atoi(strtok(NULL, ";"));
		
		if (idUsuario == usuarioLogado->id) {
			qtdJogosCarrinhoLida++;
		}
	}

	qtdJogosCarrinho = &qtdJogosCarrinhoLida;
	fclose(arquivo);
}

void cadastrarJogo(Jogo *novoJogo){
	imprimirCabecalho("CADASTRAR JOGO", 14);

	FILE *arquivoJogos = fopen("DB/jogos.txt", "a"); 

	novoJogo->id = gerarProximoId("DB/jogos.txt"); // Atribui um novo ID único

	printf("\nNome do Jogo: ");
	fgets(novoJogo->nome, sizeof(novoJogo->nome), stdin);
	novoJogo->nome[strcspn(novoJogo->nome, "\n")] = 0; // Remove a quebra de linha
	
	printf("Gênero: ");
	fgets(novoJogo->genero, sizeof(novoJogo->genero), stdin);
	novoJogo->genero[strcspn(novoJogo->genero, "\n")] = 0;

	printf("Desenvolvedora: ");
	fgets(novoJogo->desenvolvedora, sizeof(novoJogo->desenvolvedora), stdin);
	novoJogo->desenvolvedora[strcspn(novoJogo->desenvolvedora, "\n")] = 0;

	printf("Data de Lançamento (DD/MM/AAAA): ");
	scanf("%d/%d/%d", &novoJogo->dataLancamento.dia, &novoJogo->dataLancamento.mes, &novoJogo->dataLancamento.ano);
	getchar();

	printf("Descrição: ");
	fgets(novoJogo->descricao, sizeof(novoJogo->descricao), stdin);
	novoJogo->descricao[strcspn(novoJogo->descricao, "\n")] = 0;

	printf("Preço (R$): ");
	scanf("%f", &novoJogo->preco);
	getchar();

	printf("Estoque: ");
	scanf("%d", &novoJogo->estoque);
	getchar();

	// SALVA: id;nomeVendedor;nome;genero;descricao;desenvolvedora;dataLancamento;preco;estoque\n
	fprintf(
		arquivoJogos,
		"%d;%s;%s;%s;%s;%s;%02d/%02d/%d;%.2f;%d\n",
		novoJogo->id,
		usuarioLogado->nomeUsuario,
		novoJogo->nome,
		novoJogo->genero,
		novoJogo->descricao,
		novoJogo->desenvolvedora,
		novoJogo->dataLancamento.dia,
		novoJogo->dataLancamento.mes,
		novoJogo->dataLancamento.ano,
		novoJogo->preco,
		novoJogo->estoque
	);
	
	fclose(arquivoJogos); // Fecha o arquivo

	colorirPrintf("[ JOGO CADASTRADO COM SUCESSO ]", GREEN, true);
	system("pause");
}

void mostrarVenda(Jogo *jogo) {
	if(strcmp(jogo->nomeVendedor, usuarioLogado->nomeUsuario) == 0){
		printf("\nID: ..................... %d\n", jogo->id);
		printf("Nome: ................... %s\n", jogo->nome);
		printf("Preço: .................. R$ %.2f\n", jogo->preco);
		printf("Gênero: ................. %s\n", jogo->genero);
		printf("Desenvolvedora: ......... %s\n", jogo->desenvolvedora);
		printf("Estoque: ................ %d\n", jogo->estoque);
		printf("Data de lançamento: ..... %02d/%02d/%d\n", jogo->dataLancamento.dia, jogo->dataLancamento.mes, jogo->dataLancamento.ano);
		printf("Descrição: .............. %s\n\n", jogo->descricao);
	}
}

void listarVendas() {
	carregarJogos();
	for (int i = 0; i < *qtdJogos; i++) {
		mostrarVenda(jogos[i]);
	}
	system("pause");
}