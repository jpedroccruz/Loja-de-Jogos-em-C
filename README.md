# 🎮 Retrô Games — Loja de Jogos em C

Sistema de loja de jogos eletrônicos desenvolvido em **C**, com interface de terminal, cadastro e autenticação de usuários, catálogo de jogos, carrinho de compras e contas empresariais para vendedores. Os dados são persistidos em arquivos de texto na pasta `DB/`.

---

## 📋 Funcionalidades

### Para todos os usuários

- **Cadastro e login** de usuários
- **Edição de perfil** (nome, e-mail, senha, telefone, endereço, data de nascimento, saldo)
- **Ativação de conta empresarial** (vendedor)
- **Listagem de jogos** disponíveis na loja
- **Busca de jogos por nome**
- **Visualização de detalhes** de um jogo (preço, gênero, desenvolvedora, estoque, data de lançamento, descrição)
- **Carrinho de compras**: adicionar, editar quantidade e remover jogos
- **Finalização de compra** com resumo do total a pagar

### Para contas empresariais (vendedores)

- **Cadastro de novos jogos** na loja
- **Visualização de vendas** (jogos cadastrados pelo próprio vendedor)

---

## 📁 Estrutura do Projeto

```
Loja de Jogos em C/
├── main.c                 # Ponto de entrada e fluxo principal de menus
├── varglobais.h           # Variáveis globais compartilhadas entre módulos
├── compiler.txt           # Comando de compilação
├── README.md              # Este arquivo
├── DB/                    # Banco de dados em arquivos de texto
│   ├── jogos.txt          # Catálogo de jogos
│   ├── usuarios.txt       # Cadastro de usuários
│   ├── carrinho.txt       # Itens do carrinho de compras
│   ├── temp.txt           # Arquivo temporário
│   └── usuariosTemp.txt   # Arquivo temporário de usuários
├── Jogo/
│   ├── jogo.h             # Struct Jogo e declarações de funções de jogos
│   └── jogo.c             # Lógica de jogos (listar, buscar, cadastrar, carrinho)
├── Menu/
│   ├── menu.h             # Declarações de funções de interface/menus
│   └── menu.c             # Renderização de menus, cabeçalhos e fluxos de interação
├── Usuario/
│   ├── usuario.h          # Structs Usuario, Endereco, Data, Carrinho e funções
│   └── usuario.c          # Lógica de usuários (cadastro, login, perfil, carrinho, compra)
└── Utils/
    ├── utils.h            # Cores ANSI e declarações de utilitários
    └── utils.c            # Impressão colorida e validação de campos de entrada
```

---

## 🛠 Pré-requisitos

- Compilador **GCC** (MinGW no Windows)
- Sistema operacional **Windows** (o código usa `windows.h`, `conio.h` e `system("cls")`)

> ⚠️ Este projeto foi desenvolvido e testado para Windows. Em Linux/macOS, algumas chamadas (`system("cls")`, `Sleep`, `conio.h`, `windows.h`) não funcionarão sem adaptações.

---

## ▶️ Como Compilar e Executar

Na raiz do projeto, execute o comando informado em `compiler.txt`:

```sh
gcc main.c menu/menu.c jogo/jogo.c usuario/usuario.c utils/utils.c -o projeto
```

Depois, rode o executável gerado:

```sh
projeto.exe
```

---

## 🎯 Como Usar

Ao iniciar, você verá o menu principal:

```
[ 1 ] Entrar
[ 2 ] Cadastrar
[ 3 ] Sair
```

### Fluxo de uso típico

1. **Cadastre-se** (opção 2) preenchendo nome completo, nome de usuário, e-mail, senha, telefone, data de nascimento, endereço e saldo inicial.
2. **Entre** (opção 1) com seu nome de usuário e senha.
3. No menu logado, escolha uma das opções:
   - **Comprar jogo**: navegue pelo catálogo, busque por nome, visualize detalhes e adicione ao carrinho.
   - **Carrinho de Compras**: veja os itens adicionados, edite quantidades, remova produtos ou finalize a compra.
   - **Visualizar perfil**: edite seus dados, exclua o perfil ou (se for pessoa física) ative uma conta empresarial.
   - **Deslogar**: retorne ao menu inicial.
4. Se você ativar uma **conta empresarial**, poderá **cadastrar jogos** e **visualizar suas vendas** no perfil.

---

## 💾 Formato dos Arquivos de Dados

Os dados são armazenados em arquivos de texto separados por ponto-e-vírgula (`;`):

- **`DB/usuarios.txt`**: dados cadastrais dos usuários
- **`DB/jogos.txt`**: `id;nomeVendedor;nome;genero;descricao;desenvolvedora;dia/mes/ano;preco;estoque`
- **`DB/carrinho.txt`**: `idCarrinho;idUsuario;idJogo;qtdJogo`

---

## 🎨 Tecnologias e Recursos

- **Linguagem**: C (ANSI C)
- **Interface**: terminal com menus interativos e cores via sequências de escape ANSI
- **Persistência**: arquivos de texto (sem banco de dados externo)
- **Compilador**: GCC

---

## 👨‍💻 Autores

Desenvolvido como projeto de loja de jogos em C.

- [jpedroccruz](https://github.com/jpedroccruz)
- [aliciamariazm](https://github.com/aliciamariazm)
- [isabollita](https://github.com/isabollita)
- [Die5Go](https://github.com/Die5Go)

---

## 📄 Licença

Este projeto está sob a licença MIT.
