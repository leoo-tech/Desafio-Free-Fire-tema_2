#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>  // Required for clock() to measure time
#include <ctype.h> // Required for tolower() in stricmp

#ifdef _WIN32
#define LIMPAR_TELA "cls"
#else
#define LIMPAR_TELA "clear"
#endif

// A case-insensitive string comparison. Because life is too short for case-sensitive searches.
int stricmp(char const *a, char const *b)
{
  for (;; a++, b++)
  {
    int d = tolower((unsigned char)*a) - tolower((unsigned char)*b);
    if (d != 0 || !*a)
      return d;
  }
}

// --- STRUCT DEFINITION ---
// Evolved to include priority. It's now a "Componente," not just an "Item." How official.
typedef struct
{
  char nome[30];
  char tipo[20];
  int quantidade;
  int prioridade;
} Componente;

// --- GLOBAL VARIABLES ---
#define CAPACIDADE_MAXIMA 20
Componente mochila[CAPACIDADE_MAXIMA];
int totalComponentes = 0;
// sortedState: 0=unsorted, 1=by name, 2=by type, 3=by priority. Our little state machine.
int sortedState = 0;

// --- FUNCTION PROTOTYPES ---
void limparBufferEntrada();
void inserirComponente();
void listarComponentes();
void menuOrdenacao();
void bubbleSortPorNome();
void insertionSortPorTipo();
void selectionSortPorPrioridade();
void buscarBinariaPorNome();

// --- MAIN FUNCTION ---
int main()
{
  int opcao;
  do
  {
    system(LIMPAR_TELA);
    printf("\n=== Plano de Fuga: Nivel Mestre ===\n");
    printf("Componentes na Mochila: %d/%d\n", totalComponentes, CAPACIDADE_MAXIMA);

    // Display the current sorted state to the user. A small affordance.
    printf("Estado da Lista: ");
    if (sortedState == 0)
      printf("Nao ordenada\n");
    else if (sortedState == 1)
      printf("Ordenada por NOME\n");
    else if (sortedState == 2)
      printf("Ordenada por TIPO\n");
    else if (sortedState == 3)
      printf("Ordenada por PRIORIDADE\n");

    printf("-------------------------------------\n");
    printf("1. Inserir Componente\n");
    printf("2. Listar Componentes Atuais\n");
    printf("3. Menu de Ordenacao Estrategica\n");
    printf("4. Buscar Componente-Chave (Busca Binaria)\n");
    printf("0. Sair e Enfrentar o Destino\n");
    printf("-------------------------------------\n");
    printf("Escolha sua acao: ");

    scanf("%d", &opcao);
    limparBufferEntrada();

    switch (opcao)
    {
    case 1:
      inserirComponente();
      break;
    case 2:
      listarComponentes();
      break;
    case 3:
      menuOrdenacao();
      break;
    case 4:
      buscarBinariaPorNome();
      break;
    case 0:
      break;
    default:
      printf("Comando invalido. A ilha nao tolera erros.\n");
    }
    if (opcao != 0)
    {
      printf("\nPressione Enter para continuar...");
      getchar();
    }
  } while (opcao != 0);

  printf("Voce ativou a torre. O helicopetero esta a caminho...\n");
  return 0;
}

void limparBufferEntrada()
{
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

void inserirComponente()
{
  system(LIMPAR_TELA);
  if (totalComponentes >= CAPACIDADE_MAXIMA)
  {
    printf("Inventario cheio. Nao e possivel adicionar mais componentes.\n");
    return;
  }

  printf("--- Cadastro de Componente ---\n");
  printf("Nome do Componente: ");
  fgets(mochila[totalComponentes].nome, 30, stdin);
  mochila[totalComponentes].nome[strcspn(mochila[totalComponentes].nome, "\n")] = 0;

  printf("Tipo (Controle, Suporte, Propulsao, etc.): ");
  fgets(mochila[totalComponentes].tipo, 20, stdin);
  mochila[totalComponentes].tipo[strcspn(mochila[totalComponentes].tipo, "\n")] = 0;

  printf("Quantidade: ");
  scanf("%d", &mochila[totalComponentes].quantidade);

  printf("Prioridade de Montagem (1-10): ");
  scanf("%d", &mochila[totalComponentes].prioridade);
  limparBufferEntrada();

  totalComponentes++;
  sortedState = 0; // Any new addition throws the list into chaos.
  printf("\nComponente '%s' adicionado. A ordem foi perdida.\n", mochila[totalComponentes - 1].nome);
}

void listarComponentes()
{
  system(LIMPAR_TELA);
  printf("\n--- Inventario Atual (%d/%d) ---\n", totalComponentes, CAPACIDADE_MAXIMA);
  if (totalComponentes == 0)
  {
    printf("Seu inventario esta perigosamente vazio.\n");
  }
  else
  {
    printf("%-20s | %-15s | %-4s | %-10s\n", "NOME", "TIPO", "QTD", "PRIORIDADE");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < totalComponentes; i++)
    {
      printf("%-20s | %-15s | %-4d | %-10d\n", mochila[i].nome, mochila[i].tipo, mochila[i].quantidade, mochila[i].prioridade);
    }
  }
  printf("------------------------------------------------------------\n");
}

void menuOrdenacao()
{
  int opcao;
  system(LIMPAR_TELA);
  printf("\n--- Menu de Ordenacao Estrategica ---\n");
  printf("Escolha o criterio para organizar seus componentes:\n");
  printf("1. Por NOME (Bubble Sort)\n");
  printf("2. Por TIPO (Insertion Sort)\n");
  printf("3. Por PRIORIDADE (Selection Sort)\n");
  printf("0. Cancelar\n");
  printf("-------------------------------------\n");
  printf("Sua estrategia: ");
  scanf("%d", &opcao);
  limparBufferEntrada();

  switch (opcao)
  {
  case 1:
    bubbleSortPorNome();
    break;
  case 2:
    insertionSortPorTipo();
    break;
  case 3:
    selectionSortPorPrioridade();
    break;
  case 0:
    printf("Ordenacao cancelada.\n");
    break;
  default:
    printf("Estrategia desconhecida.\n");
  }
}

void bubbleSortPorNome()
{
  if (totalComponentes < 2)
  {
    printf("Nao ha o que ordenar.\n");
    return;
  }

  long long comparacoes = 0;
  clock_t inicio = clock(); // Start the timer

  // The classic, plodding Bubble Sort. Watch the comparisons pile up.
  for (int i = 0; i < totalComponentes - 1; i++)
  {
    for (int j = 0; j < totalComponentes - i - 1; j++)
    {
      comparacoes++;
      if (stricmp(mochila[j].nome, mochila[j + 1].nome) > 0)
      {
        Componente temp = mochila[j];
        mochila[j] = mochila[j + 1];
        mochila[j + 1] = temp;
      }
    }
  }

  clock_t fim = clock();                                                  // Stop the timer
  double tempoGasto = ((double)(fim - inicio)) / CLOCKS_PER_SEC * 1000.0; // in milliseconds

  sortedState = 1;
  listarComponentes();
  printf("\n--- Relatorio de Desempenho (Bubble Sort por Nome) ---\n");
  printf("Numero de Comparacoes: %lld\n", comparacoes);
  printf("Tempo de Execucao: %.4f ms\n", tempoGasto);
}

void insertionSortPorTipo()
{
  if (totalComponentes < 2)
  {
    printf("Nao ha o que ordenar.\n");
    return;
  }

  long long comparacoes = 0;
  clock_t inicio = clock();

  // Insertion Sort. Slightly more refined. It builds the final sorted array one item at a time.
  for (int i = 1; i < totalComponentes; i++)
  {
    Componente chave = mochila[i];
    int j = i - 1;
    while (j >= 0 && (comparacoes++, stricmp(mochila[j].tipo, chave.tipo) > 0))
    {
      mochila[j + 1] = mochila[j];
      j = j - 1;
    }
    mochila[j + 1] = chave;
  }

  clock_t fim = clock();
  double tempoGasto = ((double)(fim - inicio)) / CLOCKS_PER_SEC * 1000.0;

  sortedState = 2;
  listarComponentes();
  printf("\n--- Relatorio de Desempenho (Insertion Sort por Tipo) ---\n");
  printf("Numero de Comparacoes: %lld\n", comparacoes);
  printf("Tempo de Execucao: %.4f ms\n", tempoGasto);
}

void selectionSortPorPrioridade()
{
  if (totalComponentes < 2)
  {
    printf("Nao ha o que ordenar.\n");
    return;
  }

  long long comparacoes = 0;
  clock_t inicio = clock();

  // Selection Sort. Methodical. Finds the minimum, puts it in place. Repeats.
  for (int i = 0; i < totalComponentes - 1; i++)
  {
    int min_idx = i;
    for (int j = i + 1; j < totalComponentes; j++)
    {
      comparacoes++;
      // Sorting by priority, highest number first (descending)
      if (mochila[j].prioridade > mochila[min_idx].prioridade)
      {
        min_idx = j;
      }
    }
    Componente temp = mochila[min_idx];
    mochila[min_idx] = mochila[i];
    mochila[i] = temp;
  }

  clock_t fim = clock();
  double tempoGasto = ((double)(fim - inicio)) / CLOCKS_PER_SEC * 1000.0;

  sortedState = 3;
  listarComponentes();
  printf("\n--- Relatorio de Desempenho (Selection Sort por Prioridade) ---\n");
  printf("Numero de Comparacoes: %lld\n", comparacoes);
  printf("Tempo de Execucao: %.4f ms\n", tempoGasto);
}

void buscarBinariaPorNome()
{
  system(LIMPAR_TELA);
  // The gatekeeper. No sorting by name, no entry.
  if (sortedState != 1)
  {
    printf("\nALERTA: A Busca Binaria requer que a mochila esteja ordenada por NOME.\n");
    printf("Use a Opcao 3 no menu principal para organizar a mochila primeiro.\n");
    return;
  }
  if (totalComponentes == 0)
  {
    printf("Nao ha componentes para buscar.\n");
    return;
  }

  char nomeBusca[30];
  printf("--- Busca Binaria por Componente-Chave ---\n");
  printf("Nome do componente a buscar: ");
  fgets(nomeBusca, 30, stdin);
  nomeBusca[strcspn(nomeBusca, "\n")] = 0;

  int baixo = 0, alto = totalComponentes - 1;
  int encontrado = 0;

  while (baixo <= alto)
  {
    int meio = baixo + (alto - baixo) / 2;
    int res = stricmp(mochila[meio].nome, nomeBusca);
    if (res == 0)
    {
      printf("\n--- Componente-Chave Encontrado! ---\n");
      printf("Nome: %s\nTipo: %s\nQuantidade: %d\nPrioridade: %d\n", mochila[meio].nome, mochila[meio].tipo, mochila[meio].quantidade, mochila[meio].prioridade);
      encontrado = 1;
      break;
    }
    if (res < 0)
      baixo = meio + 1;
    else
      alto = meio - 1;
  }

  if (!encontrado)
  {
    printf("\nComponente-chave '%s' nao foi encontrado no inventario.\n", nomeBusca);
  }
}