/*
 * PROJETO: Sistema de Gerenciamento de Biblioteca
 * AUTOR: Allan Zaleski, Gustavo Teles, Atyla Silva
 * DESCRIÇÃO: Sistema completo para gerenciamento de acervo bibliográfico
 *             com persistência em arquivos e múltiplas funcionalidades
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LIVROS 1000
#define MAX_TITULO 100
#define MAX_AUTOR 50
#define MAX_USUARIOS 500
#define ARQUIVO_LIVROS "livros.dat"
#define ARQUIVO_USUARIOS "usuarios.dat"
#define ARQUIVO_EMPRESTIMOS "emprestimos.dat"

typedef struct {
    int id;
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    char isbn[14];
    int ano;
    char categoria[30];
    int quantidade;
    int disponivel;
} Livro;

typedef struct {
    int id;
    char nome[50];
    char email[50];
    char telefone[15];
    int livros_emprestados;
} Usuario;

typedef struct {
    int id;
    int id_livro;
    int id_usuario;
    time_t data_emprestimo;
    time_t data_devolucao;
    int devolvido;
} Emprestimo;

Livro biblioteca[MAX_LIVROS];
Usuario usuarios[MAX_USUARIOS];
Emprestimo emprestimos[MAX_LIVROS * 2];

int total_livros = 0;
int total_usuarios = 0;
int total_emprestimos = 0;

// Protótipos das funções
void carregarDados();
void salvarDados();
void menuPrincipal();
void cadastrarLivro();
void listarLivros();
void buscarLivro();
void cadastrarUsuario();
void realizarEmprestimo();
void realizarDevolucao();
void relatorios();
void gerarRelatorioAtrasos();
int gerarIDLivro();
int gerarIDUsuario();
int gerarIDEmprestimo();
void limparBuffer();
void pausarTela();

// Função para carregar dados dos arquivos
void carregarDados() {
    FILE *arq;
    
    // Carregar livros
    arq = fopen(ARQUIVO_LIVROS, "rb");
    if (arq != NULL) {
        total_livros = fread(biblioteca, sizeof(Livro), MAX_LIVROS, arq);
        fclose(arq);
    }
    
    // Carregar usuários
    arq = fopen(ARQUIVO_USUARIOS, "rb");
    if (arq != NULL) {
        total_usuarios = fread(usuarios, sizeof(Usuario), MAX_USUARIOS, arq);
        fclose(arq);
    }
    
    // Carregar empréstimos
    arq = fopen(ARQUIVO_EMPRESTIMOS, "rb");
    if (arq != NULL) {
        total_emprestimos = fread(emprestimos, sizeof(Emprestimo), MAX_LIVROS * 2, arq);
        fclose(arq);
    }
}

// Função para salvar dados nos arquivos
void salvarDados() {
    FILE *arq;
    
    arq = fopen(ARQUIVO_LIVROS, "wb");
    if (arq != NULL) {
        fwrite(biblioteca, sizeof(Livro), total_livros, arq);
        fclose(arq);
    }
    
    arq = fopen(ARQUIVO_USUARIOS, "wb");
    if (arq != NULL) {
        fwrite(usuarios, sizeof(Usuario), total_usuarios, arq);
        fclose(arq);
    }
    
    arq = fopen(ARQUIVO_EMPRESTIMOS, "wb");
    if (arq != NULL) {
        fwrite(emprestimos, sizeof(Emprestimo), total_emprestimos, arq);
        fclose(arq);
    }
}

// Menu principal
void menuPrincipal() {
    int opcao;
    
    do {
        printf("\n╔══════════════════════════════════════╗\n");
        printf("║      SISTEMA DE BIBLIOTECA v2.0      ║\n");
        printf("╠══════════════════════════════════════╣\n");
        printf("║ 1 - Cadastrar Livro                  ║\n");
        printf("║ 2 - Listar Livros                    ║\n");
        printf("║ 3 - Buscar Livro                     ║\n");
        printf("║ 4 - Cadastrar Usuário                ║\n");
        printf("║ 5 - Realizar Empréstimo              ║\n");
        printf("║ 6 - Realizar Devolução               ║\n");
        printf("║ 7 - Relatórios                       ║\n");
        printf("║ 8 - Gerar Relatório de Atrasos       ║\n");
        printf("║ 0 - Sair                             ║\n");
        printf("╚══════════════════════════════════════╝\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        limparBuffer();
        
        switch(opcao) {
            case 1: cadastrarLivro(); break;
            case 2: listarLivros(); break;
            case 3: buscarLivro(); break;
            case 4: cadastrarUsuario(); break;
            case 5: realizarEmprestimo(); break;
            case 6: realizarDevolucao(); break;
            case 7: relatorios(); break;
            case 8: gerarRelatorioAtrasos(); break;
            case 0: 
                printf("\n💾 Salvando dados...\n");
                salvarDados();
                printf("👋 Saindo do sistema. Até logo!\n");
                break;
            default: 
                printf("\n❌ Opção inválida!\n");
                pausarTela();
        }
    } while(opcao != 0);
}

// Cadastrar novo livro
void cadastrarLivro() {
    if (total_livros >= MAX_LIVROS) {
        printf("\n❌ Limite máximo de livros atingido!\n");
        pausarTela();
        return;
    }
    
    Livro novo;
    novo.id = gerarIDLivro();
    
    printf("\n📚 CADASTRAR NOVO LIVRO\n");
    printf("ID Gerado: %d\n", novo.id);
    
    printf("Título: ");
    fgets(novo.titulo, MAX_TITULO, stdin);
    novo.titulo[strcspn(novo.titulo, "\n")] = 0;
    
    printf("Autor: ");
    fgets(novo.autor, MAX_AUTOR, stdin);
    novo.autor[strcspn(novo.autor, "\n")] = 0;
    
    printf("ISBN: ");
    fgets(novo.isbn, 14, stdin);
    novo.isbn[strcspn(novo.isbn, "\n")] = 0;
    
    printf("Ano: ");
    scanf("%d", &novo.ano);
    limparBuffer();
    
    printf("Categoria: ");
    fgets(novo.categoria, 30, stdin);
    novo.categoria[strcspn(novo.categoria, "\n")] = 0;
    
    printf("Quantidade: ");
    scanf("%d", &novo.quantidade);
    limparBuffer();
    
    novo.disponivel = 1;
    
    biblioteca[total_livros] = novo;
    total_livros++;
    
    printf("\n✅ Livro cadastrado com sucesso!\n");
    pausarTela();
}

// Listar todos os livros
void listarLivros() {
    printf("\n📖 LISTA DE LIVROS (%d cadastrados)\n", total_livros);
    printf("┌──────┬────────────────────────────┬────────────────────┬──────────────┬────────┬─────────┐\n");
    printf("│  ID  │          Título            │       Autor        │    ISBN      │  Ano   │   Qtd   │\n");
    printf("├──────┼────────────────────────────┼────────────────────┼──────────────┼────────┼─────────┤\n");
    
    for(int i = 0; i < total_livros; i++) {
        printf("│ %4d │ %-26.26s │ %-18.18s │ %-12.12s │ %6d │ %7d │\n",
               biblioteca[i].id, 
               biblioteca[i].titulo,
               biblioteca[i].autor,
               biblioteca[i].isbn,
               biblioteca[i].ano,
               biblioteca[i].quantidade);
    }
    printf("└──────┴────────────────────────────┴────────────────────┴──────────────┴────────┴─────────┘\n");
    pausarTela();
}

// Buscar livro por título ou autor
void buscarLivro() {
    char termo[50];
    int encontrados = 0;
    
    printf("\n🔍 BUSCAR LIVRO\n");
    printf("Digite título ou autor: ");
    fgets(termo, 50, stdin);
    termo[strcspn(termo, "\n")] = 0;
    
    // Converter para minúsculo para busca case-insensitive
    for(int i = 0; termo[i]; i++) {
        termo[i] = tolower(termo[i]);
    }
    
    printf("\n📚 RESULTADOS DA BUSCA:\n");
    for(int i = 0; i < total_livros; i++) {
        char tituloLower[MAX_TITULO];
        char autorLower[MAX_AUTOR];
        
        // Converter título e autor para minúsculo
        strcpy(tituloLower, biblioteca[i].titulo);
        strcpy(autorLower, biblioteca[i].autor);
        for(int j = 0; tituloLower[j]; j++) tituloLower[j] = tolower(tituloLower[j]);
        for(int j = 0; autorLower[j]; j++) autorLower[j] = tolower(autorLower[j]);
        
        if(strstr(tituloLower, termo) != NULL || strstr(autorLower, termo) != NULL) {
            printf("\n📗 ID: %d\n", biblioteca[i].id);
            printf("📖 Título: %s\n", biblioteca[i].titulo);
            printf("👤 Autor: %s\n", biblioteca[i].autor);
            printf("🏷️  ISBN: %s\n", biblioteca[i].isbn);
            printf("📅 Ano: %d\n", biblioteca[i].ano);
            printf("📊 Quantidade: %d\n", biblioteca[i].quantidade);
            printf("✅ Disponível: %s\n", biblioteca[i].disponivel ? "Sim" : "Não");
            encontrados++;
        }
    }
    
    if(encontrados == 0) {
        printf("\n❌ Nenhum livro encontrado!\n");
    } else {
        printf("\n🔍 %d livro(s) encontrado(s)\n", encontrados);
    }
    pausarTela();
}

// Cadastrar usuário
void cadastrarUsuario() {
    if (total_usuarios >= MAX_USUARIOS) {
        printf("\n❌ Limite máximo de usuários atingido!\n");
        pausarTela();
        return;
    }
    
    Usuario novo;
    novo.id = gerarIDUsuario();
    
    printf("\n👤 CADASTRAR USUÁRIO\n");
    printf("ID Gerado: %d\n", novo.id);
    
    printf("Nome: ");
    fgets(novo.nome, 50, stdin);
    novo.nome[strcspn(novo.nome, "\n")] = 0;
    
    printf("Email: ");
    fgets(novo.email, 50, stdin);
    novo.email[strcspn(novo.email, "\n")] = 0;
    
    printf("Telefone: ");
    fgets(novo.telefone, 15, stdin);
    novo.telefone[strcspn(novo.telefone, "\n")] = 0;
    
    novo.livros_emprestados = 0;
    
    usuarios[total_usuarios] = novo;
    total_usuarios++;
    
    printf("\n✅ Usuário cadastrado com sucesso!\n");
    pausarTela();
}

// Realizar empréstimo
void realizarEmprestimo() {
    int id_livro, id_usuario;
    int idx_livro = -1, idx_usuario = -1;
    
    printf("\n📋 REALIZAR EMPRÉSTIMO\n");
    
    printf("ID do Livro: ");
    scanf("%d", &id_livro);
    limparBuffer();
    
    printf("ID do Usuário: ");
    scanf("%d", &id_usuario);
    limparBuffer();
    
    // Buscar livro
    for(int i = 0; i < total_livros; i++) {
        if(biblioteca[i].id == id_livro) {
            idx_livro = i;
            break;
        }
    }
    
    // Buscar usuário
    for(int i = 0; i < total_usuarios; i++) {
        if(usuarios[i].id == id_usuario) {
            idx_usuario = i;
            break;
        }
    }
    
    if(idx_livro == -1) {
        printf("❌ Livro não encontrado!\n");
        pausarTela();
        return;
    }
    
    if(idx_usuario == -1) {
        printf("❌ Usuário não encontrado!\n");
        pausarTela();
        return;
    }
    
    if(!biblioteca[idx_livro].disponivel) {
        printf("❌ Livro não disponível para empréstimo!\n");
        pausarTela();
        return;
    }
    
    if(usuarios[idx_usuario].livros_emprestados >= 3) {
        printf("❌ Usuário atingiu limite de 3 livros!\n");
        pausarTela();
        return;
    }
    
    // Realizar empréstimo
    Emprestimo novo;
    novo.id = gerarIDEmprestimo();
    novo.id_livro = id_livro;
    novo.id_usuario = id_usuario;
    novo.data_emprestimo = time(NULL);
    novo.data_devolucao = novo.data_emprestimo + (14 * 24 * 60 * 60); // 14 dias
    novo.devolvido = 0;
    
    emprestimos[total_emprestimos] = novo;
    total_emprestimos++;
    
    // Atualizar status
    biblioteca[idx_livro].quantidade--;
    if(biblioteca[idx_livro].quantidade == 0) {
        biblioteca[idx_livro].disponivel = 0;
    }
    
    usuarios[idx_usuario].livros_emprestados++;
    
    printf("\n✅ Empréstimo realizado com sucesso!\n");
    printf("📅 Data de devolução: %s", ctime(&novo.data_devolucao));
    pausarTela();
}

// Gerar relatório de atrasos
void gerarRelatorioAtrasos() {
    time_t agora = time(NULL);
    int atrasos = 0;
    
    printf("\n⚠️  RELATÓRIO DE ATRASOS\n");
    printf("┌──────────┬────────────────────┬────────────────────┬────────────────────┐\n");
    printf("│ ID Emp.  │      Usuário       │       Livro        │   Data Devolução   │\n");
    printf("├──────────┼────────────────────┼────────────────────┼────────────────────┤\n");
    
    for(int i = 0; i < total_emprestimos; i++) {
        if(!emprestimos[i].devolvido && emprestimos[i].data_devolucao < agora) {
            // Buscar informações do usuário e livro
            char nome_usuario[50] = "Não encontrado";
            char titulo_livro[MAX_TITULO] = "Não encontrado";
            
            for(int j = 0; j < total_usuarios; j++) {
                if(usuarios[j].id == emprestimos[i].id_usuario) {
                    strcpy(nome_usuario, usuarios[j].nome);
                    break;
                }
            }
            
            for(int j = 0; j < total_livros; j++) {
                if(biblioteca[j].id == emprestimos[i].id_livro) {
                    strcpy(titulo_livro, biblioteca[j].titulo);
                    break;
                }
            }
            
            printf("│ %8d │ %-18.18s │ %-18.18s │ %s │\n",
                   emprestimos[i].id,
                   nome_usuario,
                   titulo_livro,
                   ctime(&emprestimos[i].data_devolucao));
            atrasos++;
        }
    }
    printf("└──────────┴────────────────────┴────────────────────┴────────────────────┘\n");
    printf("📊 Total de atrasos: %d\n", atrasos);
    pausarTela();
}

// Funções auxiliares
int gerarIDLivro() {
    static int id = 1000;
    return id++;
}

int gerarIDUsuario() {
    static int id = 2000;
    return id++;
}

int gerarIDEmprestimo() {
    static int id = 3000;
    return id++;
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausarTela() {
    printf("\nPressione Enter para continuar...");
    getchar();
}

void realizarDevolucao() {
    printf("\n📚 Função de devolução em desenvolvimento...\n");
    pausarTela();
}

void relatorios() {
    printf("\n📊 Função de relatórios em desenvolvimento...\n");
    pausarTela();
}

// Função principal
int main() {
    printf("🚀 Inicializando Sistema de Biblioteca...\n");
    carregarDados();
    printf("✅ Dados carregados: %d livros, %d usuários, %d empréstimos\n", 
           total_livros, total_usuarios, total_emprestimos);
    
    menuPrincipal();
    
    return 0;
}
