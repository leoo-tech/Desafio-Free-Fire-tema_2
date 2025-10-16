#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> // For strcasecmp

#ifdef _WIN32
#define LIMPAR_TELA "cls"
#else
#define LIMPAR_TELA "clear"
#endif

// A case-insensitive string comparison function because the original demo
// showed the agony of case-sensitivity. Let's add this small mercy.
// Returns 0 if strings are equal, like strcmp.
int stricmp(char const *a, char const *b)
{
  for (;; a++, b++)
  {
    int d = tolower((unsigned char)*a) - tolower((unsigned char)*b);
    if (d != 0 || !*a)
      return d;
  }
}

// --- STRUCT DEFINITIONS ---

// The blueprint for an item remains the same. A constant in a sea of change.
typedef struct
{
  char nome[30];
  char tipo[20];
  int quantidade;
} Item;

// The Node for our linked list. A container for an Item and a signpost to the next Node.
typedef struct No
{
  Item dados;
  struct No *proximo;
} No;

// --- VECTOR IMPLEMENTATION ---

#define CAPACIDADE_MAXIMA 10
Item mochilaVetor[CAPACIDADE_MAXIMA];
int totalItensVetor = 0;
int vetorOrdenado = 0; // A flag to track if we've imposed order on the chaos. 0=false, 1=true.

void inserirItemVetor()
{
  system(LIMPAR_TELA);
  if (totalItensVetor >= CAPACIDADE_MAXIMA)
  {
    printf("Mochila (Vetor) cheia. Impossivel adicionar.\n");
    return;
  }
  Item novoItem;
  printf("--- Adicionar Item (Vetor) ---\n");
  printf("Nome: ");
  fgets(novoItem.nome, 30, stdin);
  novoItem.nome[strcspn(novoItem.nome, "\n")] = 0;
  printf("Tipo: ");
  fgets(novoItem.tipo, 20, stdin);
  novoItem.tipo[strcspn(novoItem.tipo, "\n")] = 0;
  printf("Quantidade: ");
  scanf("%d", &novoItem.quantidade);
  getchar(); // Consume newline

  mochilaVetor[totalItensVetor] = novoItem;
  totalItensVetor++;
  vetorOrdenado = 0; // The list is chaotic again. Sorting is required.
  printf("Item '%s' adicionado.\n", novoItem.nome);
}

void listarItensVetor()
{
  system(LIMPAR_TELA);
  printf("\n--- Itens na Mochila (Vetor) [%d/%d] ---\n", totalItensVetor, CAPACIDADE_MAXIMA);
  if (totalItensVetor == 0)
  {
    printf("Vazio.\n");
  }
  else
  {
    for (int i = 0; i < totalItensVetor; i++)
    {
      printf("- %s (Tipo: %s, Qtd: %d)\n", mochilaVetor[i].nome, mochilaVetor[i].tipo, mochilaVetor[i].quantidade);
    }
  }
  printf("---------------------------------------\n");
}

void ordenarVetor()
{
  system(LIMPAR_TELA);
  if (totalItensVetor < 2)
  {
    printf("Nao ha itens suficientes para ordenar.\n");
    vetorOrdenado = 1;
    return;
  }
  // Bubble Sort: A slow, painful, but educational way to sort things.
  for (int i = 0; i < totalItensVetor - 1; i++)
  {
    for (int j = 0; j < totalItensVetor - i - 1; j++)
    {
      if (stricmp(mochilaVetor[j].nome, mochilaVetor[j + 1].nome) > 0)
      {
        Item temp = mochilaVetor[j];
        mochilaVetor[j] = mochilaVetor[j + 1];
        mochilaVetor[j + 1] = temp;
      }
    }
  }
  vetorOrdenado = 1;
  printf("Mochila (Vetor) ordenada por nome.\n");
  listarItensVetor();
}

void buscarSequencialVetor()
{
  if (totalItensVetor == 0)
  {
    printf("Mochila vazia.\n");
    return;
  }
  char nome[30];
  int comparacoes = 0;
  printf("Buscar (Sequencial) por nome: ");
  fgets(nome, 30, stdin);
  nome[strcspn(nome, "\n")] = 0;

  int encontrado = 0;
  for (int i = 0; i < totalItensVetor; i++)
  {
    comparacoes++;
    if (stricmp(mochilaVetor[i].nome, nome) == 0)
    {
      printf("\n--- Encontrado! ---\n");
      printf("Item: %s (Tipo: %s, Qtd: %d)\n", mochilaVetor[i].nome, mochilaVetor[i].tipo, mochilaVetor[i].quantidade);
      encontrado = 1;
      break;
    }
  }
  if (!encontrado)
    printf("Item '%s' nao encontrado.\n", nome);
  printf("Numero de comparacoes (Sequencial): %d\n", comparacoes);
}

void buscarBinariaVetor()
{
  if (!vetorOrdenado)
  {
    printf("Erro: A mochila precisa ser ordenada antes de usar a busca binaria.\n");
    return;
  }
  if (totalItensVetor == 0)
  {
    printf("Mochila vazia.\n");
    return;
  }

  char nome[30];
  int comparacoes = 0;
  printf("Buscar (Binaria) por nome: ");
  fgets(nome, 30, stdin);
  nome[strcspn(nome, "\n")] = 0;

  int baixo = 0, alto = totalItensVetor - 1;
  int encontrado = 0;
  while (baixo <= alto)
  {
    int meio = baixo + (alto - baixo) / 2;
    comparacoes++;
    int res = stricmp(mochilaVetor[meio].nome, nome);
    if (res == 0)
    {
      printf("\n--- Encontrado! ---\n");
      printf("Item: %s (Tipo: %s, Qtd: %d)\n", mochilaVetor[meio].nome, mochilaVetor[meio].tipo, mochilaVetor[meio].quantidade);
      encontrado = 1;
      break;
    }
    if (res < 0)
      baixo = meio + 1;
    else
      alto = meio - 1;
  }

  if (!encontrado)
    printf("Item '%s' nao encontrado.\n", nome);
  printf("Numero de comparacoes (Binaria): %d\n", comparacoes);
}

void menuVetor()
{
  int opcao;
  do
  {
    printf("\n--- Menu Mochila com VETOR ---\n");
    printf("1. Inserir Item\n2. Listar Itens\n3. Ordenar Itens (Necessario para Busca Binaria)\n4. Buscar (Sequencial)\n5. Buscar (Binaria)\n0. Voltar\nEscolha: ");
    scanf("%d", &opcao);
    getchar(); // Consume newline
    switch (opcao)
    {
    case 1:
      inserirItemVetor();
      break;
    case 2:
      listarItensVetor();
      break;
    case 3:
      ordenarVetor();
      break;
    case 4:
      buscarSequencialVetor();
      break;
    case 5:
      buscarBinariaVetor();
      break;
    }
  } while (opcao != 0);
}

// --- LINKED LIST IMPLEMENTATION ---

No *mochilaLista = NULL; // The head pointer. Our anchor in the storm. Initially points to nothing.

void inserirItemLista()
{
  system(LIMPAR_TELA);
  Item novoItem;
  printf("--- Adicionar Item (Lista Encadeada) ---\n");
  printf("Nome: ");
  fgets(novoItem.nome, 30, stdin);
  novoItem.nome[strcspn(novoItem.nome, "\n")] = 0;
  printf("Tipo: ");
  fgets(novoItem.tipo, 20, stdin);
  novoItem.tipo[strcspn(novoItem.tipo, "\n")] = 0;
  printf("Quantidade: ");
  scanf("%d", &novoItem.quantidade);
  getchar(); // Consume newline

  // Allocate memory for the new node. If this fails, the universe is against you.
  No *novoNo = (No *)malloc(sizeof(No));
  novoNo->dados = novoItem;
  novoNo->proximo = mochilaLista; // The new node points to the old head of the list.
  mochilaLista = novoNo;          // The new node becomes the new head.
  printf("Item '%s' adicionado.\n", novoItem.nome);
}

void listarItensLista()
{
  system(LIMPAR_TELA);
  printf("\n--- Itens na Mochila (Lista Encadeada) ---\n");
  if (mochilaLista == NULL)
  {
    printf("Vazio.\n");
  }
  else
  {
    No *atual = mochilaLista;
    while (atual != NULL)
    {
      printf("- %s (Tipo: %s, Qtd: %d)\n", atual->dados.nome, atual->dados.tipo, atual->dados.quantidade);
      atual = atual->proximo;
    }
  }
  printf("-----------------------------------------\n");
}

void buscarSequencialLista()
{
  if (mochilaLista == NULL)
  {
    printf("Mochila vazia.\n");
    return;
  }
  char nome[30];
  int comparacoes = 0;
  printf("Buscar (Sequencial) por nome: ");
  fgets(nome, 30, stdin);
  nome[strcspn(nome, "\n")] = 0;

  No *atual = mochilaLista;
  int encontrado = 0;
  while (atual != NULL)
  {
    comparacoes++;
    if (stricmp(atual->dados.nome, nome) == 0)
    {
      printf("\n--- Encontrado! ---\n");
      printf("Item: %s (Tipo: %s, Qtd: %d)\n", atual->dados.nome, atual->dados.tipo, atual->dados.quantidade);
      encontrado = 1;
      break;
    }
    atual = atual->proximo;
  }
  if (!encontrado)
    printf("Item '%s' nao encontrado.\n", nome);
  printf("Numero de comparacoes (Sequencial): %d\n", comparacoes);
}

void liberarLista()
{
  No *atual = mochilaLista;
  No *proximo;
  while (atual != NULL)
  {
    proximo = atual->proximo;
    free(atual); // Free the memory, or it will be lost forever.
    atual = proximo;
  }
  mochilaLista = NULL;
}

void menuLista()
{
  int opcao;
  do
  {
    printf("\n--- Menu Mochila com LISTA ENCADEADA ---\n");
    printf("1. Inserir Item\n2. Listar Itens\n3. Buscar (Sequencial)\n0. Voltar\nEscolha: ");
    scanf("%d", &opcao);
    getchar(); // Consume newline
    switch (opcao)
    {
    case 1:
      inserirItemLista();
      break;
    case 2:
      listarItensLista();
      break;
    case 3:
      buscarSequencialLista();
      break;
    }
  } while (opcao != 0);
}

// --- MAIN PROGRAM ---

int main()
{
  int opcao;
  do
  {
    printf("\n==== Desafio: Nivel Aventureiro ====\n");
    printf("Escolha a implementacao da mochila:\n");
    printf("1. Usar Vetor (Lista Sequencial)\n");
    printf("2. Usar Lista Encadeada\n");
    printf("0. Sair\n");
    printf("====================================\n");
    printf("Escolha: ");
    scanf("%d", &opcao);
    getchar(); // Consume newline

    system(LIMPAR_TELA);
    switch (opcao)
    {
    case 1:
      menuVetor();
      break;
    case 2:
      menuLista();
      break;
    case 0:
      break;
    default:
      printf("Opcao invalida.\n");
    }
  } while (opcao != 0);

  liberarLista(); // A crucial final step. We must return what we borrowed from memory.
  printf("Saindo do programa. A ilha te aguarda...\n");
  return 0;
}