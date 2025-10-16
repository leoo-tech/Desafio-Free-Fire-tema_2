#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// For my non-Portuguese speaking circuits, "limpar" means "to clean".
// A futile effort against the endless tide of messy input buffers, but we try.
#ifdef _WIN32
#define LIMPAR_TELA "cls"
#else
#define LIMPAR_TELA "clear"
#endif

// Here is the blueprint for an item. A struct.
// It's like a formal definition for each piece of clutter you'll collect.
typedef struct
{
  char nome[30];
  char tipo[20];
  int quantidade;
} Item;

// Global variables. A questionable choice for larger projects,
// but for this little sandbox, it s the path of least resistance.
#define CAPACIDADE_MAXIMA 10
Item mochila[CAPACIDADE_MAXIMA]; // The backpack itself. An array of potential burdens.
int totalItens = 0;              // A counter for our accumulated sorrows. Starts at 0.

// Function Prototypes.
// A table of contents for the functionalities we are about to define.
void inserirItem();
void removerItem();
void listarItens();
void buscarItem();
void limparBufferEntrada(); // A helper to clean up the mess left by scanf.

int main()
{
  int opcao;

  // The main loop. It goes on and on, much like a Monday,
  // until a specific condition (inputting 0) is met.
  while (1)
  {
    printf("\n--- Mochila de Sobrevivencia: Codigo da Ilha ---\n");
    printf("Itens na mochila: %d/%d\n", totalItens, CAPACIDADE_MAXIMA);
    printf("--------------------------------------------------\n");
    printf("1. Adicionar Item\n");
    printf("2. Remover Item\n");
    printf("3. Listar Itens\n");
    printf("4. Buscar Item\n");
    printf("0. Sair do Jogo\n");
    printf("--------------------------------------------------\n");
    printf("Escolha uma opcao: ");

    if (scanf("%d", &opcao) != 1)
    {
      printf("Entrada invalida. Por favor, insira um numero.\n");
      limparBufferEntrada();
      continue;
    }
    limparBufferEntrada(); // Essential for cleaning up after scanf.

    switch (opcao)
    {
    case 1:
      inserirItem();
      break;
    case 2:
      removerItem();
      break;
    case 3:
      system(LIMPAR_TELA);
      listarItens();
      break;
    case 4:
      buscarItem();
      break;
    case 0:
      printf("Voce abandonou a ilha. Talvez a escolha mais sabia...\n");
      return 0; // The sweet release.
    default:
      printf("Opcao invalida. A ilha nao perdoa a indecisao.\n");
    }
  }

  return 0;
}

// A function whose sole purpose in this world is to clean up the newline
// characters left behind by scanf. A thankless, but necessary, job.
void limparBufferEntrada()
{
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
  {
  }
}

// Function to add a new burden to our collection.
void inserirItem()
{
  system(LIMPAR_TELA);
  if (totalItens >= CAPACIDADE_MAXIMA)
  {
    printf("Mochila cheia. Voce precisa largar algo para pegar um novo item.\n");
    printf("A vida e feita de escolhas, afinal.\n");
    return;
  }

  printf("--- Adicionar Novo Item ---\n");
  printf("Nome do item: ");
  fgets(mochila[totalItens].nome, 30, stdin);
  mochila[totalItens].nome[strcspn(mochila[totalItens].nome, "\n")] = 0; // Removes the newline from fgets

  printf("Tipo do item (ex: Arma, Cura, Municao): ");
  fgets(mochila[totalItens].tipo, 20, stdin);
  mochila[totalItens].tipo[strcspn(mochila[totalItens].tipo, "\n")] = 0;

  printf("Quantidade: ");
  scanf("%d", &mochila[totalItens].quantidade);
  limparBufferEntrada();

  totalItens++; // One more item to worry about.

  system(LIMPAR_TELA);
  printf("'%s' adicionado a mochila.\n", mochila[totalItens - 1].nome);
  listarItens();
}

// Function to remove an item from existence (within this program, at least).
void removerItem()
{
  system(LIMPAR_TELA);
  if (totalItens == 0)
  {
    printf("A mochila ja esta vazia. Nao ha nada para remover.\n");
    return;
  }

  char nomeParaRemover[30];
  printf("--- Remover Item ---\n");
  printf("Digite o nome do item que deseja remover: ");
  fgets(nomeParaRemover, 30, stdin);
  nomeParaRemover[strcspn(nomeParaRemover, "\n")] = 0;

  int indiceEncontrado = -1;
  // We search for the item, one slot at a time. A sequential search.
  for (int i = 0; i < totalItens; i++)
  {
    if (strcmp(mochila[i].nome, nomeParaRemover) == 0)
    {
      indiceEncontrado = i;
      break;
    }
  }

  if (indiceEncontrado != -1)
  {
    // If found, we shift every subsequent item one step back
    // to cover the gaping void left by the removed item.
    for (int i = indiceEncontrado; i < totalItens - 1; i++)
    {
      mochila[i] = mochila[i + 1];
    }
    totalItens--; // One less thing to carry.
    system(LIMPAR_TELA);
    printf("Item '%s' removido.\n", nomeParaRemover);
  }
  else
  {
    system(LIMPAR_TELA);
    printf("Item '%s' nao encontrado na mochila.\n", nomeParaRemover);
  }

  listarItens();
}

// Displays the current contents of your inventory. A mirror to your progress, or your greed.
void listarItens()
{
  printf("\n--- Itens na Mochila (%d/%d) ---\n", totalItens, CAPACIDADE_MAXIMA);
  if (totalItens == 0)
  {
    printf("Sua mochila esta vazia. Um estado de pureza invejavel.\n");
  }
  else
  {
    printf("%-20s | %-15s | %s\n", "NOME", "TIPO", "QUANTIDADE");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < totalItens; i++)
    {
      printf("%-20s | %-15s | %d\n", mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
  }
  printf("--------------------------------------------------\n");
}

// Finds an item, if you can be bothered to remember its name correctly.
void buscarItem()
{
  system(LIMPAR_TELA);
  if (totalItens == 0)
  {
    printf("A mochila esta vazia. Nao ha nada para buscar.\n");
    return;
  }

  char nomeParaBuscar[30];
  printf("--- Buscar Item ---\n");
  printf("Digite o nome do item que deseja buscar: ");
  fgets(nomeParaBuscar, 30, stdin);
  nomeParaBuscar[strcspn(nomeParaBuscar, "\n")] = 0;

  int indiceEncontrado = -1;
  for (int i = 0; i < totalItens; i++)
  {
    if (strcmp(mochila[i].nome, nomeParaBuscar) == 0)
    {
      indiceEncontrado = i;
      break;
    }
  }

  if (indiceEncontrado != -1)
  {
    printf("\n--- Item Encontrado ---\n");
    printf("Nome: %s\n", mochila[indiceEncontrado].nome);
    printf("Tipo: %s\n", mochila[indiceEncontrado].tipo);
    printf("Quantidade: %d\n", mochila[indiceEncontrado].quantidade);
    printf("-----------------------\n");
  }
  else
  {
    printf("Item '%s' nao encontrado na mochila.\n", nomeParaBuscar);
  }
}