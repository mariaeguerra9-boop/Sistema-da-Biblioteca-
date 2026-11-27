
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura dos livros
typedef struct {
    int codigo;
    char titulo[100];
    char autor[100];
    int ano;
    int quantidade;
    int disponiveis;
} Livro;

// Estrutura dos leitores
typedef struct {
    int codigo;
    char nome[100];
    char contato[100];
} Leitor;

// Estrutura dos emprestimos
typedef struct {
    int codigo;
    int livro;
    int leitor;
    int ativo;
} Emprestimo;

// Estrutura da biblioteca
typedef struct {
    Livro *livros;
    Leitor *leitores;
    Emprestimo *emprestimos;

    int qtdLivros, qtdLeitores, qtdEmprestimos;
    int capLivros, capLeitores, capEmprestimos;
    int proximoEmprestimo;
} Biblioteca;


// Funcao para ler numeros
int lerNumero() {
    int numero;

    if (scanf("%d", &numero) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return -1;
    }

    getchar();
    return numero;
}

// Funcao para ler textos
void lerTexto(char texto[]) {
    fgets(texto, 100, stdin);
    texto[strcspn(texto, "\n")] = '\0';
}

// Procurar livro
int procurarLivro(Biblioteca *b, int codigo) {
    for (int i = 0; i < b->qtdLivros; i++) {
        if (b->livros[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

// Procurar leitor
int procurarLeitor(Biblioteca *b, int codigo) {
    for (int i = 0; i < b->qtdLeitores; i++) {
        if (b->leitores[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

// Aumentar espaco dos livros
int aumentarLivros(Biblioteca *b) {
    if (b->qtdLivros == b->capLivros) {
        int nova = b->capLivros * 2;

        Livro *aux = (Livro *)realloc(
            b->livros, nova * sizeof(Livro)
        );

        if (aux == NULL) {
            return 0;
        }

        b->livros = aux;
        b->capLivros = nova;
    }

    return 1;
}

// Aumentar espaco dos leitores
int aumentarLeitores(Biblioteca *b) {
    if (b->qtdLeitores == b->capLeitores) {
        int nova = b->capLeitores * 2;

        Leitor *aux = (Leitor *)realloc(
            b->leitores, nova * sizeof(Leitor)
        );

        if (aux == NULL) {
            return 0;
        }

        b->leitores = aux;
        b->capLeitores = nova;
    }

    return 1;
}

// Aumentar espaco dos emprestimos
int aumentarEmprestimos(Biblioteca *b) {
    if (b->qtdEmprestimos == b->capEmprestimos) {
        int nova = b->capEmprestimos * 2;

        Emprestimo *aux = (Emprestimo *)realloc(
            b->emprestimos, nova * sizeof(Emprestimo)
        );

        if (aux == NULL) {
            return 0;
        }

        b->emprestimos = aux;
        b->capEmprestimos = nova;
    }

    return 1;
}


// Cadastrar livro
void cadastrarLivro(Biblioteca *b) {
    int codigo;

    printf("\nCodigo do livro: ");
    codigo = lerNumero();

    if (codigo <= 0 || procurarLivro(b, codigo) != -1) {
        printf("Codigo invalido ou ja cadastrado!\n");
        return;
    }

    if (!aumentarLivros(b)) {
        printf("Erro de memoria!\n");
        return;
    }

    Livro *l = &b->livros[b->qtdLivros];

    l->codigo = codigo;

    printf("Titulo: ");
    lerTexto(l->titulo);

    printf("Autor: ");
    lerTexto(l->autor);

    printf("Ano: ");
    l->ano = lerNumero();

    printf("Quantidade: ");
    l->quantidade = lerNumero();

    if (l->ano <= 0 || l->quantidade <= 0) {
        printf("Dados invalidos!\n");
        return;
    }

    l->disponiveis = l->quantidade;

    b->qtdLivros++;

    printf("Livro cadastrado com sucesso!\n");
}


// Listar livros
void listarLivros(Biblioteca *b) {
    if (b->qtdLivros == 0) {
        printf("\nNenhum livro cadastrado!\n");
        return;
    }

    for (int i = 0; i < b->qtdLivros; i++) {
        printf("\nCodigo: %d\n", b->livros[i].codigo);
        printf("Titulo: %s\n", b->livros[i].titulo);
        printf("Autor: %s\n", b->livros[i].autor);
        printf("Ano: %d\n", b->livros[i].ano);
        printf("Quantidade: %d\n", b->livros[i].quantidade);
        printf("Disponiveis: %d\n", b->livros[i].disponiveis);
    }
}


// Pesquisar livro
void pesquisarLivro(Biblioteca *b) {
    int opcao, codigo, encontrou = 0;
    char titulo[100];

    printf("\n1 - Pesquisar por codigo\n");
    printf("2 - Pesquisar por titulo\n");
    printf("Escolha: ");

    opcao = lerNumero();

    if (opcao == 1) {
        printf("Digite o codigo: ");
        codigo = lerNumero();

        int pos = procurarLivro(b, codigo);

        if (pos != -1) {
            printf("Titulo: %s\n", b->livros[pos].titulo);
            printf("Autor: %s\n", b->livros[pos].autor);
            printf("Disponiveis: %d\n",
                   b->livros[pos].disponiveis);
        } else {
            printf("Livro nao encontrado!\n");
        }
    }
    else if (opcao == 2) {
        printf("Digite o titulo: ");
        lerTexto(titulo);

        for (int i = 0; i < b->qtdLivros; i++) {
            if (strstr(b->livros[i].titulo, titulo) != NULL) {
                printf("\nCodigo: %d\n", b->livros[i].codigo);
                printf("Titulo: %s\n", b->livros[i].titulo);
                printf("Autor: %s\n", b->livros[i].autor);
                encontrou = 1;
            }
        }

        if (!encontrou) {
            printf("Livro nao encontrado!\n");
        }
    }
    else {
        printf("Opcao invalida!\n");
    }
}


// Editar livro
void editarLivro(Biblioteca *b) {
    int codigo;

    printf("Codigo do livro: ");
    codigo = lerNumero();

    int pos = procurarLivro(b, codigo);

    if (pos == -1) {
        printf("Livro nao encontrado!\n");
        return;
    }

    Livro *l = &b->livros[pos];

    printf("Novo titulo: ");
    lerTexto(l->titulo);

    printf("Novo autor: ");
    lerTexto(l->autor);

    printf("Novo ano: ");
    int ano = lerNumero();

    printf("Nova quantidade: ");
    int quantidade = lerNumero();

    int emprestados = l->quantidade - l->disponiveis;

    if (ano <= 0 || quantidade <= 0 ||
        quantidade < emprestados) {
        printf("Dados invalidos!\n");
        return;
    }

    l->ano = ano;
    l->quantidade = quantidade;
    l->disponiveis = quantidade - emprestados;

    printf("Livro atualizado!\n");
}


// Excluir livro
void excluirLivro(Biblioteca *b) {
    int codigo;

    printf("Codigo do livro: ");
    codigo = lerNumero();

    int pos = procurarLivro(b, codigo);

    if (pos == -1) {
        printf("Livro nao encontrado!\n");
        return;
    }

    for (int i = 0; i < b->qtdEmprestimos; i++) {
        if (b->emprestimos[i].livro == codigo &&
            b->emprestimos[i].ativo == 1) {
            printf("Livro possui emprestimo ativo!\n");
            return;
        }
    }

    for (int i = pos; i < b->qtdLivros - 1; i++) {
        b->livros[i] = b->livros[i + 1];
    }

    b->qtdLivros--;

    printf("Livro excluido!\n");
}


// Cadastrar leitor
void cadastrarLeitor(Biblioteca *b) {
    int codigo;

    printf("Codigo do leitor: ");
    codigo = lerNumero();

    if (codigo <= 0 || procurarLeitor(b, codigo) != -1) {
        printf("Codigo invalido ou ja cadastrado!\n");
        return;
    }

    if (!aumentarLeitores(b)) {
        printf("Erro de memoria!\n");
        return;
    }

    Leitor *l = &b->leitores[b->qtdLeitores];

    l->codigo = codigo;

    printf("Nome: ");
    lerTexto(l->nome);

    printf("Contato: ");
    lerTexto(l->contato);

    b->qtdLeitores++;

    printf("Leitor cadastrado!\n");
}


// Listar leitores
void listarLeitores(Biblioteca *b) {
    if (b->qtdLeitores == 0) {
        printf("Nenhum leitor cadastrado!\n");
        return;
    }

    for (int i = 0; i < b->qtdLeitores; i++) {
        printf("\nCodigo: %d\n", b->leitores[i].codigo);
        printf("Nome: %s\n", b->leitores[i].nome);
        printf("Contato: %s\n", b->leitores[i].contato);
    }
}


// Registrar emprestimo
void registrarEmprestimo(Biblioteca *b) {
    int codigoLivro, codigoLeitor;

    printf("Codigo do livro: ");
    codigoLivro = lerNumero();

    printf("Codigo do leitor: ");
    codigoLeitor = lerNumero();

    int posLivro = procurarLivro(b, codigoLivro);
    int posLeitor = procurarLeitor(b, codigoLeitor);

    if (posLivro == -1 || posLeitor == -1) {
        printf("Livro ou leitor nao encontrado!\n");
        return;
    }

    if (b->livros[posLivro].disponiveis <= 0) {
        printf("Livro indisponivel!\n");
        return;
    }

    if (!aumentarEmprestimos(b)) {
        printf("Erro de memoria!\n");
        return;
    }

    Emprestimo *e = &b->emprestimos[b->qtdEmprestimos];

    e->codigo = b->proximoEmprestimo;
    e->livro = codigoLivro;
    e->leitor = codigoLeitor;
    e->ativo = 1;

    b->proximoEmprestimo++;
    b->qtdEmprestimos++;

    b->livros[posLivro].disponiveis--;

    printf("Emprestimo realizado!\n");
    printf("Codigo do emprestimo: %d\n", e->codigo);
}


// Registrar devolucao
void registrarDevolucao(Biblioteca *b) {
    int codigo;

    printf("Codigo do emprestimo: ");
    codigo = lerNumero();

    for (int i = 0; i < b->qtdEmprestimos; i++) {
        if (b->emprestimos[i].codigo == codigo &&
            b->emprestimos[i].ativo == 1) {

            int pos = procurarLivro(b, b->emprestimos[i].livro);

            if (pos == -1) {
                printf("Livro nao encontrado!\n");
                return;
            }

            b->emprestimos[i].ativo = 0;
            b->livros[pos].disponiveis++;

            printf("Devolucao realizada!\n");
            return;
        }
    }

    printf("Emprestimo inexistente ou ja devolvido!\n");
}


// Listar emprestimos
void listarEmprestimos(Biblioteca *b) {
    int encontrou = 0;

    for (int i = 0; i < b->qtdEmprestimos; i++) {
        if (b->emprestimos[i].ativo == 1) {
            int posLivro = procurarLivro(
                b, b->emprestimos[i].livro
            );

            int posLeitor = procurarLeitor(
                b, b->emprestimos[i].leitor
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


// Relatorio
void relatorio(Biblioteca *b) {
    int disponiveis = 0;
    int emprestados = 0;
    int ativos = 0;

    for (int i = 0; i < b->qtdLivros; i++) {
        disponiveis += b->livros[i].disponiveis;

        emprestados += b->livros[i].quantidade -
                       b->livros[i].disponiveis;
    }

    for (int i = 0; i < b->qtdEmprestimos; i++) {
        if (b->emprestimos[i].ativo == 1) {
            ativos++;
        }
    }

    printf("\n===== RELATORIO =====\n");
    printf("Livros cadastrados: %d\n", b->qtdLivros);
    printf("Leitores cadastrados: %d\n", b->qtdLeitores);
    printf("Exemplares disponiveis: %d\n", disponiveis);
    printf("Exemplares emprestados: %d\n", emprestados);
    printf("Emprestimos ativos: %d\n", ativos);
}


// Menu principal
int main() {
    Biblioteca b = {0};

    // Alocacao inicial de memoria
    b.livros = (Livro *)calloc(2, sizeof(Livro));
    b.leitores = (Leitor *)calloc(2, sizeof(Leitor));
    b.emprestimos = (Emprestimo *)calloc(2, sizeof(Emprestimo));

    if (b.livros == NULL || b.leitores == NULL ||
        b.emprestimos == NULL) {

        printf("Erro ao iniciar o sistema!\n");

        free(b.livros);
        free(b.leitores);
        free(b.emprestimos);

        return 1;
    }

    b.capLivros = 2;
    b.capLeitores = 2;
    b.capEmprestimos = 2;
    b.proximoEmprestimo = 1;

    int opcao;

    do {
        printf("\n===== SISTEMA DE BIBLIOTECA =====\n");
        printf("1 - Cadastrar livro\n");
        printf("2 - Listar livros\n");
        printf("3 - Pesquisar livro\n");
        printf("4 - Editar livro\n");
        printf("5 - Excluir livro\n");
        printf("6 - Cadastrar leitor\n");
        printf("7 - Listar leitores\n");
        printf("8 - Registrar emprestimo\n");
        printf("9 - Registrar devolucao\n");
        printf("10 - Listar emprestimos\n");
        printf("11 - Relatorio\n");
        printf("0 - Sair\n");

        printf("Escolha uma opcao: ");
        opcao = lerNumero();

        switch (opcao) {
            case 1:
                cadastrarLivro(&b);
                break;

            case 2:
                listarLivros(&b);
                break;

            case 3:
                pesquisarLivro(&b);
                break;

            case 4:
                editarLivro(&b);
                break;

            case 5:
                excluirLivro(&b);
                break;

            case 6:
                cadastrarLeitor(&b);
                break;

            case 7:
                listarLeitores(&b);
                break;

            case 8:
                registrarEmprestimo(&b);
                break;

            case 9:
                registrarDevolucao(&b);
                break;

            case 10:
                listarEmprestimos(&b);
                break;

            case 11:
                relatorio(&b);
                break;

            case 0:
                printf("Encerrando o sistema...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    // Liberar memoria
    free(b.livros);
    free(b.leitores);
    free(b.emprestimos);

    printf("Memoria liberada!\n");

    return 0;
}
