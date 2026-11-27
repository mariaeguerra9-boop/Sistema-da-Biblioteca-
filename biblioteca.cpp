
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 100

// ESTRUTURA DOS LIVROS
typedef struct {
    int codigo;
    char titulo[TAM];
    char autor[TAM];
    int ano;
    int quantidade;
    int disponiveis;
} Livro;

// ESTRUTURA DOS LEITORES
typedef struct {
    int codigo;
    char nome[TAM];
    char contato[TAM];
} Leitor;

// ESTRUTURA DOS EMPRESTIMOS
typedef struct {
    int codigo;
    int codigoLivro;
    int codigoLeitor;
    int ativo;
} Emprestimo;

// ESTRUTURA PRINCIPAL
typedef struct {
    Livro *livros;
    Leitor *leitores;
    Emprestimo *emprestimos;

    int totalLivros;
    int totalLeitores;
    int totalEmprestimos;

    int capacidadeLivros;
    int capacidadeLeitores;
    int capacidadeEmprestimos;

    int proximoEmprestimo;
} Biblioteca;


// ========================================
// FUNCOES DE ENTRADA
// ========================================

int lerInteiro(const char mensagem[]) {
    char entrada[TAM];
    char *fim;
    long numero;

    while (1) {
        printf("%s", mensagem);

        if (fgets(entrada, TAM, stdin) == NULL) {
            return 0;
        }

        numero = strtol(entrada, &fim, 10);

        while (*fim == ' ' || *fim == '\t' ||
               *fim == '\n' || *fim == '\r') {
            fim++;
        }

        if (fim != entrada && *fim == '\0' &&
            numero >= 0 && numero <= 2147483647L) {
            return (int)numero;
        }

        printf("Digite um numero valido!\n");
    }
}

void lerTexto(const char mensagem[], char texto[]) {
    int c;

    while (1) {
        printf("%s", mensagem);

        if (fgets(texto, TAM, stdin) == NULL) {
            texto[0] = '\0';
            return;
        }

        if (strchr(texto, '\n') == NULL) {
            while ((c = getchar()) != '\n' && c != EOF);
        }

        texto[strcspn(texto, "\n")] = '\0';

        if (strlen(texto) > 0) {
            return;
        }

        printf("O campo nao pode ficar vazio!\n");
    }
}


// ========================================
// FUNCOES DE PESQUISA
// ========================================

int buscarLivro(Biblioteca *b, int codigo) {
    for (int i = 0; i < b->totalLivros; i++) {
        if (b->livros[i].codigo == codigo) {
            return i;
        }
    }

    return -1;
}

int buscarLeitor(Biblioteca *b, int codigo) {
    for (int i = 0; i < b->totalLeitores; i++) {
        if (b->leitores[i].codigo == codigo) {
            return i;
        }
    }

    return -1;
}

int buscarEmprestimo(Biblioteca *b, int codigo) {
    for (int i = 0; i < b->totalEmprestimos; i++) {
        if (b->emprestimos[i].codigo == codigo &&
            b->emprestimos[i].ativo == 1) {
            return i;
        }
    }

    return -1;
}


// ========================================
// ALOCACAO DINAMICA
// ========================================

int aumentarLivros(Biblioteca *b) {
    if (b->totalLivros < b->capacidadeLivros) {
        return 1;
    }

    int novaCapacidade = b->capacidadeLivros * 2;

    Livro *novo = (Livro *)realloc(
        b->livros,
        novaCapacidade * sizeof(Livro)
    );

    if (novo == NULL) {
        printf("Erro ao reservar memoria!\n");
        return 0;
    }

    b->livros = novo;
    b->capacidadeLivros = novaCapacidade;

    return 1;
}

int aumentarLeitores(Biblioteca *b) {
    if (b->totalLeitores < b->capacidadeLeitores) {
        return 1;
    }

    int novaCapacidade = b->capacidadeLeitores * 2;

    Leitor *novo = (Leitor *)realloc(
        b->leitores,
        novaCapacidade * sizeof(Leitor)
    );

    if (novo == NULL) {
        printf("Erro ao reservar memoria!\n");
        return 0;
    }

    b->leitores = novo;
    b->capacidadeLeitores = novaCapacidade;

    return 1;
}

int aumentarEmprestimos(Biblioteca *b) {
    if (b->totalEmprestimos < b->capacidadeEmprestimos) {
        return 1;
    }

    int novaCapacidade = b->capacidadeEmprestimos * 2;

    Emprestimo *novo = (Emprestimo *)realloc(
        b->emprestimos,
        novaCapacidade * sizeof(Emprestimo)
    );

    if (novo == NULL) {
        printf("Erro ao reservar memoria!\n");
        return 0;
    }

    b->emprestimos = novo;
    b->capacidadeEmprestimos = novaCapacidade;

    return 1;
}


// ========================================
// CADASTRAR LIVRO
// ========================================

void cadastrarLivro(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do livro: ");

    if (codigo == 0 || buscarLivro(b, codigo) != -1) {
        printf("Codigo invalido ou ja cadastrado!\n");
        return;
    }

    int ano = lerInteiro("Ano de publicacao: ");
    int quantidade = lerInteiro("Quantidade de exemplares: ");

    if (ano < 1 || ano > 9999 || quantidade < 1) {
        printf("Dados invalidos!\n");
        return;
    }

    if (!aumentarLivros(b)) {
        return;
    }

    Livro *l = &b->livros[b->totalLivros];

    l->codigo = codigo;
    l->ano = ano;
    l->quantidade = quantidade;
    l->disponiveis = quantidade;

    lerTexto("Titulo: ", l->titulo);
    lerTexto("Autor: ", l->autor);

    b->totalLivros++;

    printf("Livro cadastrado com sucesso!\n");
}


// ========================================
// LISTAR LIVROS
// ========================================

void listarLivros(Biblioteca *b) {
    if (b->totalLivros == 0) {
        printf("Nenhum livro cadastrado!\n");
        return;
    }

    printf("\n===== LIVROS CADASTRADOS =====\n");

    for (int i = 0; i < b->totalLivros; i++) {
        Livro *l = &b->livros[i];

        printf("\nCodigo: %d\n", l->codigo);
        printf("Titulo: %s\n", l->titulo);
        printf("Autor: %s\n", l->autor);
        printf("Ano: %d\n", l->ano);
        printf("Quantidade: %d\n", l->quantidade);
        printf("Disponiveis: %d\n", l->disponiveis);
    }
}


// ========================================
// PESQUISAR LIVROS
// ========================================

void pesquisarLivro(Biblioteca *b) {
    int opcao;
    int encontrou = 0;
    char titulo[TAM];

    printf("\n1 - Pesquisar por codigo\n");
    printf("2 - Pesquisar por titulo\n");

    opcao = lerInteiro("Escolha: ");

    switch (opcao) {
        case 1: {
            int codigo = lerInteiro("Codigo: ");
            int pos = buscarLivro(b, codigo);

            if (pos != -1) {
                Livro *l = &b->livros[pos];

                printf("\nTitulo: %s\n", l->titulo);
                printf("Autor: %s\n", l->autor);
                printf("Disponiveis: %d\n", l->disponiveis);
            } else {
                printf("Livro nao encontrado!\n");
            }
            break;
        }

        case 2:
            lerTexto("Digite o titulo ou parte dele: ", titulo);

            for (int i = 0; i < b->totalLivros; i++) {
                if (strstr(b->livros[i].titulo, titulo) != NULL) {
                    printf("\nCodigo: %d\n", b->livros[i].codigo);
                    printf("Titulo: %s\n", b->livros[i].titulo);
                    printf("Autor: %s\n", b->livros[i].autor);
                    printf("Disponiveis: %d\n",
                           b->livros[i].disponiveis);

                    encontrou = 1;
                }
            }

            if (!encontrou) {
                printf("Livro nao encontrado!\n");
            }
            break;

        default:
            printf("Opcao invalida!\n");
    }
}


// ========================================
// EDITAR LIVROS
// ========================================

void editarLivro(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do livro: ");
    int pos = buscarLivro(b, codigo);

    if (pos == -1) {
        printf("Livro nao encontrado!\n");
        return;
    }

    Livro *l = &b->livros[pos];

    char novoTitulo[TAM];
    char novoAutor[TAM];

    lerTexto("Novo titulo: ", novoTitulo);
    lerTexto("Novo autor: ", novoAutor);

    int novoAno = lerInteiro("Novo ano: ");
    int novaQuantidade = lerInteiro("Nova quantidade total: ");

    int emprestados = l->quantidade - l->disponiveis;

    if (novoAno < 1 || novoAno > 9999 ||
        novaQuantidade < 1 ||
        novaQuantidade < emprestados) {

        printf("Dados invalidos! Confira os valores.\n");
        return;
    }

    strcpy(l->titulo, novoTitulo);
    strcpy(l->autor, novoAutor);

    l->ano = novoAno;
    l->quantidade = novaQuantidade;
    l->disponiveis = novaQuantidade - emprestados;

    printf("Livro atualizado com sucesso!\n");
}


// ========================================
// EXCLUIR LIVROS
// ========================================

void excluirLivro(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do livro: ");
    int pos = buscarLivro(b, codigo);

    if (pos == -1) {
        printf("Livro nao encontrado!\n");
        return;
    }

    if (b->livros[pos].disponiveis !=
        b->livros[pos].quantidade) {

        printf("Nao e possivel excluir um livro emprestado!\n");
        return;
    }

    for (int i = pos; i < b->totalLivros - 1; i++) {
        b->livros[i] = b->livros[i + 1];
    }

    b->totalLivros--;

    printf("Livro excluido com sucesso!\n");
}


// ========================================
// CADASTRAR LEITOR
// ========================================

void cadastrarLeitor(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do leitor: ");

    if (codigo == 0 || buscarLeitor(b, codigo) != -1) {
        printf("Codigo invalido ou ja cadastrado!\n");
        return;
    }

    if (!aumentarLeitores(b)) {
        return;
    }

    Leitor *l = &b->leitores[b->totalLeitores];

    l->codigo = codigo;

    lerTexto("Nome: ", l->nome);
    lerTexto("Contato: ", l->contato);

    b->totalLeitores++;

    printf("Leitor cadastrado com sucesso!\n");
}


// ========================================
// LISTAR LEITORES
// ========================================

void listarLeitores(Biblioteca *b) {
    if (b->totalLeitores == 0) {
        printf("Nenhum leitor cadastrado!\n");
        return;
    }

    printf("\n===== LEITORES CADASTRADOS =====\n");

    for (int i = 0; i < b->totalLeitores; i++) {
        printf("\nCodigo: %d\n", b->leitores[i].codigo);
        printf("Nome: %s\n", b->leitores[i].nome);
        printf("Contato: %s\n", b->leitores[i].contato);
    }
}


// ========================================
// EXCLUIR LEITOR
// ========================================

void excluirLeitor(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do leitor: ");
    int pos = buscarLeitor(b, codigo);

    if (pos == -1) {
        printf("Leitor nao encontrado!\n");
        return;
    }

    for (int i = 0; i < b->totalEmprestimos; i++) {
        if (b->emprestimos[i].codigoLeitor == codigo) {
            printf("Nao e possivel excluir: existe historico de emprestimo!\n");
            return;
        }
    }

    for (int i = pos; i < b->totalLeitores - 1; i++) {
        b->leitores[i] = b->leitores[i + 1];
    }

    b->totalLeitores--;

    printf("Leitor excluido com sucesso!\n");
}


// ========================================
// REGISTRAR EMPRESTIMO
// ========================================

void registrarEmprestimo(Biblioteca *b) {
    int codigoLivro = lerInteiro("Codigo do livro: ");
    int codigoLeitor = lerInteiro("Codigo do leitor: ");

    int posLivro = buscarLivro(b, codigoLivro);
    int posLeitor = buscarLeitor(b, codigoLeitor);

    if (posLivro == -1) {
        printf("Livro nao encontrado!\n");
        return;
    }

    if (posLeitor == -1) {
        printf("Leitor nao encontrado!\n");
        return;
    }

    if (b->livros[posLivro].disponiveis <= 0) {
        printf("Livro indisponivel!\n");
        return;
    }

    if (!aumentarEmprestimos(b)) {
        return;
    }

    Emprestimo *e = &b->emprestimos[b->totalEmprestimos];

    e->codigo = b->proximoEmprestimo++;
    e->codigoLivro = codigoLivro;
    e->codigoLeitor = codigoLeitor;
    e->ativo = 1;

    b->livros[posLivro].disponiveis--;

    b->totalEmprestimos++;

    printf("Emprestimo realizado com sucesso!\n");
    printf("Codigo do emprestimo: %d\n", e->codigo);
}


// ========================================
// REGISTRAR DEVOLUCAO
// ========================================

void registrarDevolucao(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do emprestimo: ");

    int pos = buscarEmprestimo(b, codigo);

    if (pos == -1) {
        printf("Emprestimo inexistente ou ja devolvido!\n");
        return;
    }

    Emprestimo *e = &b->emprestimos[pos];

    int posLivro = buscarLivro(b, e->codigoLivro);

    if (posLivro == -1) {
        printf("Livro nao encontrado!\n");
        return;
    }

    e->ativo = 0;

    b->livros[posLivro].disponiveis++;

    printf("Devolucao realizada com sucesso!\n");
}


// ========================================
// LISTAR EMPRESTIMOS ATIVOS
// ========================================

void listarEmprestimos(Biblioteca *b) {
    int encontrou = 0;

    printf("\n===== EMPRESTIMOS ATIVOS =====\n");

    for (int i = 0; i < b->totalEmprestimos; i++) {
        if (b->emprestimos[i].ativo == 1) {

            int posLivro = buscarLivro(
                b, b->emprestimos[i].codigoLivro
            );

            int posLeitor = buscarLeitor(
                b, b->emprestimos[i].codigoLeitor
            );

            printf("\nCodigo do emprestimo: %d\n",
                   b->emprestimos[i].codigo);

            if (posLivro != -1) {
                printf("Livro: %s\n", b->livros[posLivro].titulo);
            }

            if (posLeitor != -1) {
                printf("Leitor: %s\n", b->leitores[posLeitor].nome);
            }

            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("Nenhum emprestimo ativo!\n");
    }
}


// ========================================
// RELATORIO GERAL
// ========================================

void gerarRelatorio(Biblioteca *b) {
    int disponiveis = 0;
    int emprestados = 0;
    int ativos = 0;

    for (int i = 0; i < b->totalLivros; i++) {
        disponiveis += b->livros[i].disponiveis;

        emprestados += b->livros[i].quantidade -
                       b->livros[i].disponiveis;
    }

    for (int i = 0; i < b->totalEmprestimos; i++) {
        if (b->emprestimos[i].ativo == 1) {
            ativos++;
        }
    }

    printf("\n===== RELATORIO DA BIBLIOTECA =====\n");

    printf("Titulos cadastrados: %d\n", b->totalLivros);
    printf("Leitores cadastrados: %d\n", b->totalLeitores);
    printf("Exemplares disponiveis: %d\n", disponiveis);
    printf("Exemplares emprestados: %d\n", emprestados);
    printf("Emprestimos ativos: %d\n", ativos);
}


// ========================================
// MENU PRINCIPAL
// ========================================

void mostrarMenu() {
    printf("\n========== SISTEMA DE BIBLIOTECA ==========\n");

    printf("1 - Cadastrar livro\n");
    printf("2 - Listar livros\n");
    printf("3 - Pesquisar livro\n");
    printf("4 - Editar livro\n");
    printf("5 - Excluir livro\n");

    printf("6 - Cadastrar leitor\n");
    printf("7 - Listar leitores\n");
    printf("8 - Excluir leitor\n");

    printf("9 - Registrar emprestimo\n");
    printf("10 - Registrar devolucao\n");
    printf("11 - Listar emprestimos ativos\n");

    printf("12 - Gerar relatorio\n");
    printf("0 - Sair\n");

    printf("===========================================\n");
}


// ========================================
// LIBERAR MEMORIA
// ========================================

void liberarMemoria(Biblioteca *b) {
    free(b->livros);
    free(b->leitores);
    free(b->emprestimos);

    b->livros = NULL;
    b->leitores = NULL;
    b->emprestimos = NULL;
}


// ========================================
// PROGRAMA PRINCIPAL
// ========================================

int main() {
    Biblioteca biblioteca = {0};

    // Alocacao inicial com calloc
    biblioteca.livros = (Livro *)calloc(2, sizeof(Livro));
    biblioteca.leitores = (Leitor *)calloc(2, sizeof(Leitor));
    biblioteca.emprestimos = (Emprestimo *)calloc(2, sizeof(Emprestimo));

    if (biblioteca.livros == NULL ||
        biblioteca.leitores == NULL ||
        biblioteca.emprestimos == NULL) {

        printf("Erro ao alocar memoria!\n");

        liberarMemoria(&biblioteca);

        return 1;
    }

    biblioteca.capacidadeLivros = 2;
    biblioteca.capacidadeLeitores = 2;
    biblioteca.capacidadeEmprestimos = 2;

    biblioteca.proximoEmprestimo = 1;

    int opcao;

    do {
        mostrarMenu();

        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                cadastrarLivro(&biblioteca);
                break;

            case 2:
                listarLivros(&biblioteca);
                break;

            case 3:
                pesquisarLivro(&biblioteca);
                break;

            case 4:
                editarLivro(&biblioteca);
                break;

            case 5:
                excluirLivro(&biblioteca);
                break;

            case 6:
                cadastrarLeitor(&biblioteca);
                break;

            case 7:
                listarLeitores(&biblioteca);
                break;

            case 8:
                excluirLeitor(&biblioteca);
                break;

            case 9:
                registrarEmprestimo(&biblioteca);
                break;

            case 10:
                registrarDevolucao(&biblioteca);
                break;

            case 11:
                listarEmprestimos(&biblioteca);
                break;

            case 12:
                gerarRelatorio(&biblioteca);
                break;

            case 0:
                printf("\nEncerrando o sistema...\n");
                break;

            default:
                printf("Opcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);

    liberarMemoria(&biblioteca);

    printf("Memoria liberada com sucesso!\n");

    return 0;
}


// Cadastrar livro
void cadastrarLivro(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do livro: ");

    if (codigo == 0 || buscarLivro(b, codigo) != -1) {
        printf("Codigo invalido ou ja cadastrado!\n");
        return;
    }

    if (!aumentarLivros(b)) {
        return;
    }

    Livro *livro = &b->livros[b->totalLivros];

    livro->codigo = codigo;

    lerTexto("Titulo: ", livro->titulo);
    lerTexto("Autor: ", livro->autor);

    livro->ano = lerInteiro("Ano de publicacao: ");
    livro->quantidade = lerInteiro("Quantidade de exemplares: ");

    if (livro->ano == 0 || livro->quantidade == 0) {
        printf("Ano e quantidade devem ser maiores que zero!\n");
        return;
    }

    livro->disponiveis = livro->quantidade;

    b->totalLivros++;

    printf("Livro cadastrado com sucesso!\n");
}

// Listar livros
void listarLivros(Biblioteca *b) {
    if (b->totalLivros == 0) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }

    printf("\n===== LIVROS CADASTRADOS =====\n");

    for (int i = 0; i < b->totalLivros; i++) {
        Livro *l = &b->livros[i];

        printf("\nCodigo: %d\n", l->codigo);
        printf("Titulo: %s\n", l->titulo);
        printf("Autor: %s\n", l->autor);
        printf("Ano: %d\n", l->ano);
        printf("Quantidade total: %d\n", l->quantidade);
        printf("Disponiveis: %d\n", l->disponiveis);
    }
}

// Pesquisar livros
void pesquisarLivro(Biblioteca *b) {
    int opcao;
    int encontrou = 0;
    char titulo[TAM];

    printf("\n1 - Pesquisar por codigo\n");
    printf("2 - Pesquisar por titulo\n");

    opcao = lerInteiro("Escolha: ");

    switch (opcao) {
        case 1: {
            int codigo = lerInteiro("Digite o codigo: ");
            int posicao = buscarLivro(b, codigo);

            if (posicao != -1) {
                Livro *l = &b->livros[posicao];

                printf("\nLivro encontrado: %s\n", l->titulo);
                printf("Autor: %s\n", l->autor);
                printf("Disponiveis: %d\n", l->disponiveis);
            } else {
                printf("Livro nao encontrado!\n");
            }
            break;
        }

        case 2:
            lerTexto("Digite o titulo ou parte dele: ", titulo);

            for (int i = 0; i < b->totalLivros; i++) {
                if (strstr(b->livros[i].titulo, titulo) != NULL) {
                    printf("\nCodigo: %d\n", b->livros[i].codigo);
                    printf("Titulo: %s\n", b->livros[i].titulo);
                    printf("Autor: %s\n", b->livros[i].autor);
                    printf("Disponiveis: %d\n",
                           b->livros[i].disponiveis);
                    encontrou = 1;
                }
            }

            if (!encontrou) {
                printf("Nenhum livro encontrado!\n");
            }
            break;

        default:
            printf("Opcao invalida!\n");
    }
}

// Editar livro
void editarLivro(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do livro: ");
    int posicao = buscarLivro(b, codigo);

    if (posicao == -1) {
        printf("Livro nao encontrado!\n");
        return;
    }

    Livro *l = &b->livros[posicao];

    printf("\nNovo titulo: ");
    lerTexto("", l->titulo);

    printf("Novo autor: ");
    lerTexto("", l->autor);

    l->ano = lerInteiro("Novo ano: ");

    int emprestados = l->quantidade - l->disponiveis;
    int novaQuantidade = lerInteiro("Nova quantidade total: ");

    if (novaQuantidade < emprestados || novaQuantidade == 0) {
        printf("Quantidade invalida! Existem %d exemplares emprestados.\n",
               emprestados);
        return;
    }

    l->quantidade = novaQuantidade;
    l->disponiveis = novaQuantidade - emprestados;

    printf("Livro atualizado com sucesso!\n");
}

// Excluir livro
void excluirLivro(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do livro: ");
    int posicao = buscarLivro(b, codigo);

    if (posicao == -1) {
        printf("Livro nao encontrado!\n");
        return;
    }

    if (b->livros[posicao].disponiveis <
        b->livros[posicao].quantidade) {
        printf("Nao e possivel excluir: existem exemplares emprestados!\n");
        return;
    }

    for (int i = posicao; i < b->totalLivros - 1; i++) {
        b->livros[i] = b->livros[i + 1];
    }

    b->totalLivros--;

    printf("Livro excluido com sucesso!\n");
}

// Cadastrar leitor
void cadastrarLeitor(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do leitor: ");

    if (codigo == 0 || buscarLeitor(b, codigo) != -1) {
        printf("Codigo invalido ou ja cadastrado!\n");
        return;
    }

    if (!aumentarLeitores(b)) {
        return;
    }

    Leitor *l = &b->leitores[b->totalLeitores];

    l->codigo = codigo;

    lerTexto("Nome: ", l->nome);
    lerTexto("Contato: ", l->contato);

    b->totalLeitores++;

    printf("Leitor cadastrado com sucesso!\n");
}

// Listar leitores
void listarLeitores(Biblioteca *b) {
    if (b->totalLeitores == 0) {
        printf("Nenhum leitor cadastrado.\n");
        return;
    }

    printf("\n===== LEITORES CADASTRADOS =====\n");

    for (int i = 0; i < b->totalLeitores; i++) {
        printf("\nCodigo: %d\n", b->leitores[i].codigo);
        printf("Nome: %s\n", b->leitores[i].nome);
        printf("Contato: %s\n", b->leitores[i].contato);
    }
}

// Excluir leitor
void excluirLeitor(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do leitor: ");
    int posicao = buscarLeitor(b, codigo);

    if (posicao == -1) {
        printf("Leitor nao encontrado!\n");
        return;
    }

    for (int i = 0; i < b->totalEmprestimos; i++) {
        if (b->emprestimos[i].codigoLeitor == codigo &&
            b->emprestimos[i].ativo == 1) {
            printf("Nao e possivel excluir: leitor possui emprestimo ativo!\n");
            return;
        }
    }

    for (int i = posicao; i < b->totalLeitores - 1; i++) {
        b->leitores[i] = b->leitores[i + 1];
    }

    b->totalLeitores--;

    printf("Leitor excluido com sucesso!\n");
}

// Registrar emprestimo
void registrarEmprestimo(Biblioteca *b) {
    int codigoLivro = lerInteiro("Codigo do livro: ");
    int codigoLeitor = lerInteiro("Codigo do leitor: ");

    int posLivro = buscarLivro(b, codigoLivro);
    int posLeitor = buscarLeitor(b, codigoLeitor);

    if (posLivro == -1) {
        printf("Livro nao encontrado!\n");
        return;
    }

    if (posLeitor == -1) {
        printf("Leitor nao encontrado!\n");
        return;
    }

    if (b->livros[posLivro].disponiveis <= 0) {
        printf("Livro indisponivel para emprestimo!\n");
        return;
    }

    if (!aumentarEmprestimos(b)) {
        return;
    }

    Emprestimo *e = &b->emprestimos[b->totalEmprestimos];

    e->codigo = b->proximoEmprestimo++;
    e->codigoLivro = codigoLivro;
    e->codigoLeitor = codigoLeitor;
    e->ativo = 1;

    b->livros[posLivro].disponiveis--;
    b->totalEmprestimos++;

    printf("Emprestimo registrado com sucesso!\n");
    printf("Codigo do emprestimo: %d\n", e->codigo);
}

// Registrar devolucao
void registrarDevolucao(Biblioteca *b) {
    int codigo = lerInteiro("Codigo do emprestimo: ");

    int posicao = buscarEmprestimo(b, codigo);

    if (posicao == -1) {
        printf("Emprestimo inexistente ou ja devolvido!\n");
        return;
    }

    Emprestimo *e = &b->emprestimos[posicao];

    int posLivro = buscarLivro(b, e->codigoLivro);

    if (posLivro == -1) {
        printf("Livro nao encontrado. Verifique o cadastro!\n");
        return;
    }

    e->ativo = 0;
    b->livros[posLivro].disponiveis++;

    printf("Devolucao realizada com sucesso!\n");
}

// Listar emprestimos ativos
void listarEmprestimos(Biblioteca *b) {
    int encontrou = 0;

    printf("\n===== EMPRESTIMOS ATIVOS =====\n");

    for (int i = 0; i < b->totalEmprestimos; i++) {
        if (b->emprestimos[i].ativo == 1) {
            int posLivro = buscarLivro(
                b, b->emprestimos[i].codigoLivro
            );

            int posLeitor = buscarLeitor(
                b, b->emprestimos[i].codigoLeitor
            );

            printf("\nCodigo do emprestimo: %d\n",
                   b->emprestimos[i].codigo);

            if (posLivro != -1) {
                printf("Livro: %s\n", b->livros[posLivro].titulo);
            }

            if (posLeitor != -1) {
                printf("Leitor: %s\n", b->leitores[posLeitor].nome);
            }

            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("Nao existem emprestimos ativos.\n");
    }
}

// Relatorio geral
void gerarRelatorio(Biblioteca *b) {
    int disponiveis = 0;
    int emprestados = 0;
    int ativos = 0;

    for (int i = 0; i < b->totalLivros; i++) {
        disponiveis += b->livros[i].disponiveis;
        emprestados += b->livros[i].quantidade -
                       b->livros[i].disponiveis;
    }

    for (int i = 0; i < b->totalEmprestimos; i++) {
        if (b->emprestimos[i].ativo == 1) {
            ativos++;
        }
    }

    printf("\n===== RELATORIO DA BIBLIOTECA =====\n");
    printf("Titulos cadastrados: %d\n", b->totalLivros);
    printf("Leitores cadastrados: %d\n", b->totalLeitores);
    printf("Exemplares disponiveis: %d\n", disponiveis);
    printf("Exemplares emprestados: %d\n", emprestados);
    printf("Emprestimos ativos: %d\n", ativos);
}

// Menu principal
void mostrarMenu() {
    printf("\n========== BIBLIOTECA ==========\n");
    printf("1 - Cadastrar livro\n");
    printf("2 - Listar livros\n");
    printf("3 - Pesquisar livro\n");
    printf("4 - Editar livro\n");
    printf("5 - Excluir livro\n");
    printf("6 - Cadastrar leitor\n");
    printf("7 - Listar leitores\n");
    printf("8 - Excluir leitor\n");
    printf("9 - Registrar emprestimo\n");
    printf("10 - Registrar devolucao\n");
    printf("11 - Listar emprestimos ativos\n");
    printf("12 - Gerar relatorio\n");
    printf("0 - Sair\n");
    printf("===============================\n");
}

// Liberar memoria
void liberarMemoria(Biblioteca *b) {
    free(b->livros);
    free(b->leitores);
    free(b->emprestimos);

    b->livros = NULL;
    b->leitores = NULL;
    b->emprestimos = NULL;
}

// Programa principal
int main() {
    Biblioteca biblioteca = {0};

    biblioteca.proximoEmprestimo = 1;

    int opcao;

    do {
        mostrarMenu();
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                cadastrarLivro(&biblioteca);
                break;

            case 2:
                listarLivros(&biblioteca);
                break;

            case 3:
                pesquisarLivro(&biblioteca);
                break;

            case 4:
                editarLivro(&biblioteca);
                break;

            case 5:
                excluirLivro(&biblioteca);
                break;

            case 6:
                cadastrarLeitor(&biblioteca);
                break;

            case 7:
                listarLeitores(&biblioteca);
                break;

            case 8:
                excluirLeitor(&biblioteca);
                break;

            case 9:
                registrarEmprestimo(&biblioteca);
                break;

            case 10:
                registrarDevolucao(&biblioteca);
                break;

            case 11:
                listarEmprestimos(&biblioteca);
                break;

            case 12:
                gerarRelatorio(&biblioteca);
                break;

            case 0:
                printf("Encerrando o sistema...\n");
                break;

            default:
                printf("Opcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);

    liberarMemoria(&biblioteca);

    printf("Memoria liberada. Programa encerrado!\n");

    return 0;
}

