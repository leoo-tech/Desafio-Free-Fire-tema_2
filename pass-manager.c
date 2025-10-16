#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENHAS 100
#define TAM_NOME 50
#define TAM_USUARIO 50
#define TAM_SENHA 50
#define TAM_TIPO 30

typedef struct
{
  char site[TAM_NOME];
  char usuario[TAM_USUARIO];
  char senha[TAM_SENHA];
  char tipo[TAM_TIPO]; // e-mail, rede social, banco, etc.
} Senha;

Senha senhas[MAX_SENHAS];
int totalSenhas = 0;

// Função para ler linha de forma segura e descartar excesso no stdin
void readLine(char *buf, int size)
{
  if (fgets(buf, size, stdin) == NULL)
  {
    buf[0] = '\0';
    return;
  }
  size_t len = strlen(buf);
  if (len > 0 && buf[len - 1] == '\n')
  {
    buf[len - 1] = '\0';
  }
  else
  {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
      ;
  }
}

// converte string para minúsculas em um buffer destino (garante terminação)
void toLowerCopy(const char *src, char *dst, int dstSize)
{
  int i;
  for (i = 0; i < dstSize - 1 && src[i] != '\0'; i++)
  {
    dst[i] = (char)tolower((unsigned char)src[i]);
  }
  dst[i] = '\0';
}

// Gera uma versão mascarada da senha em dst (garante terminação).
// Estratégia: se tamanho <= 2, mascara todos os caracteres; se > 2, mostra os 2 últimos e mascara o restante.
void maskPassword(const char *src, char *dst, int dstSize)
{
  if (dstSize <= 0)
    return;
  int len = (int)strlen(src);
  if (dstSize <= 1)
  {
    dst[0] = '\0';
    return;
  }
  int i;
  if (len <= 2)
  {
    // mascara tudo (ou até caber)
    int max = dstSize - 1;
    for (i = 0; i < len && i < max; i++)
      dst[i] = '*';
    dst[i] = '\0';
    return;
  }
  // len > 2: mostrar 2 últimos
  int visible = 2;
  int toMask = len - visible;
  int max = dstSize - 1;
  // se não couber toda a senha original, limitar ao max
  int outLen = (len <= max) ? len : max;
  // mascarar os primeiros toMask caracteres (ou até outLen-visible)
  int maskLimit = outLen - visible;
  if (maskLimit < 0)
    maskLimit = 0;
  for (i = 0; i < maskLimit; i++)
    dst[i] = '*';
  // copiar os últimos visíveis (se couberem)
  int srcStart = (len - visible);
  int j = 0;
  for (i = maskLimit; i < outLen; i++)
  {
    if (srcStart + j < len)
      dst[i] = src[srcStart + j];
    else
      dst[i] = '*';
    j++;
  }
  dst[outLen] = '\0';
}

// Função para comparar senhas por nome do site (para qsort) - case insensitive
int comparaSenhas(const void *a, const void *b)
{
  const Senha *sa = (const Senha *)a;
  const Senha *sb = (const Senha *)b;
  char s1[TAM_NOME], s2[TAM_NOME];
  toLowerCopy(sa->site, s1, sizeof(s1));
  toLowerCopy(sb->site, s2, sizeof(s2));
  return strcmp(s1, s2);
}

// procura índice por site (case-insensitive), retorna -1 se não encontrado
int findIndexBySite(const char *nome)
{
  char nomeLower[TAM_NOME];
  toLowerCopy(nome, nomeLower, sizeof(nomeLower));
  for (int i = 0; i < totalSenhas; i++)
  {
    char siteLower[TAM_NOME];
    toLowerCopy(senhas[i].site, siteLower, sizeof(siteLower));
    if (strcmp(siteLower, nomeLower) == 0)
      return i;
  }
  return -1;
}

// Cadastrar nova senha
void cadastrarSenha()
{
  if (totalSenhas >= MAX_SENHAS)
  {
    printf("Limite de senhas atingido.\n");
    return;
  }

  char buffer[TAM_NOME];
  printf("Nome do site: ");
  readLine(buffer, sizeof(buffer));
  if (buffer[0] == '\0')
  {
    printf("Nome do site vazio. Cadastro cancelado.\n");
    return;
  }
  if (findIndexBySite(buffer) != -1)
  {
    printf("Site ja cadastrado. Use outro nome ou remova o existente primeiro.\n");
    return;
  }
  strncpy(senhas[totalSenhas].site, buffer, TAM_NOME);
  senhas[totalSenhas].site[TAM_NOME - 1] = '\0';

  printf("Usuario: ");
  readLine(senhas[totalSenhas].usuario, TAM_USUARIO);

  printf("Senha: ");
  readLine(senhas[totalSenhas].senha, TAM_SENHA);

  printf("Tipo de servico (e-mail, rede social, banco, etc): ");
  readLine(senhas[totalSenhas].tipo, TAM_TIPO);

  totalSenhas++;
  printf("Cadastro realizado com sucesso!\n");
}

// Remover senha por nome do site
void removerSenha()
{
  char nome[TAM_NOME];
  printf("Digite o nome do site para remover: ");
  readLine(nome, TAM_NOME);

  int idx = findIndexBySite(nome);
  if (idx == -1)
  {
    printf("Site nao encontrado.\n");
    return;
  }
  for (int j = idx; j < totalSenhas - 1; j++)
  {
    senhas[j] = senhas[j + 1];
  }
  totalSenhas--;
  printf("Senha removida.\n");
}

// Listar todas as senhas ordenadas alfabeticamente por site (sem alterar ordem original)
void listarSenhas()
{
  if (totalSenhas == 0)
  {
    printf("Nenhuma senha cadastrada.\n");
    return;
  }
  // copia para array temporário antes de ordenar
  Senha temp[MAX_SENHAS];
  for (int i = 0; i < totalSenhas; i++)
    temp[i] = senhas[i];

  qsort(temp, totalSenhas, sizeof(Senha), comparaSenhas);

  printf("=== Lista de Senhas ===\n");
  for (int i = 0; i < totalSenhas; i++)
  {
    char masked[TAM_SENHA];
    maskPassword(temp[i].senha, masked, sizeof(masked));
    printf("Site: %s | Usuario: %s | Senha: %s | Tipo: %s\n",
           temp[i].site, temp[i].usuario, masked, temp[i].tipo);
  }
}

// Buscar senha por nome do site (busca case-insensitive)
void buscarSenha()
{
  char nome[TAM_NOME];
  printf("Digite o nome do site para buscar: ");
  readLine(nome, TAM_NOME);

  int idx = findIndexBySite(nome);
  if (idx == -1)
  {
    printf("Site nao encontrado.\n");
    return;
  }
  printf("Site: %s | Usuario: %s | Senha: %s | Tipo: %s\n",
         senhas[idx].site, senhas[idx].usuario, senhas[idx].senha, senhas[idx].tipo);
}

// Listar senhas por tipo de serviço
void listarPorTipo()
{
  char tipo[TAM_TIPO];
  printf("Digite o tipo de servico para listar (e-mail, rede social, banco, etc): ");
  readLine(tipo, TAM_TIPO);
  if (tipo[0] == '\0')
  {
    printf("Tipo vazio.\n");
    return;
  }

  int encontrou = 0;
  char tipoLower[TAM_TIPO];
  toLowerCopy(tipo, tipoLower, sizeof(tipoLower));

  for (int i = 0; i < totalSenhas; i++)
  {
    char t[TAM_TIPO];
    toLowerCopy(senhas[i].tipo, t, sizeof(t));
    if (strcmp(t, tipoLower) == 0)
    {
      char masked[TAM_SENHA];
      maskPassword(senhas[i].senha, masked, sizeof(masked));
      printf("Site: %s | Usuario: %s | Senha: %s\n",
             senhas[i].site, senhas[i].usuario, masked);
      encontrou = 1;
    }
  }
  if (!encontrou)
  {
    printf("Nenhuma senha encontrada para esse tipo.\n");
  }
}

void menu()
{
  printf("\n==== Gestor de Senhas ====\n");
  printf("1. Cadastrar nova senha\n");
  printf("2. Remover senha\n");
  printf("3. Listar todas as senhas\n");
  printf("4. Buscar senha por site\n");
  printf("5. Listar senhas por tipo de servico\n");
  printf("0. Sair\n");
  printf("Escolha uma opcao: ");
}

int main()
{
  int opcao = -1;
  char linha[32];
  do
  {
    menu();
    readLine(linha, sizeof(linha));
    if (linha[0] == '\0')
    {
      opcao = -1;
    }
    else
    {
      char *endptr;
      opcao = (int)strtol(linha, &endptr, 10);
      if (endptr == linha)
        opcao = -1;
    }

    switch (opcao)
    {
    case 1:
      cadastrarSenha();
      break;
    case 2:
      removerSenha();
      break;
    case 3:
      listarSenhas();
      break;
    case 4:
      buscarSenha();
      break;
    case 5:
      listarPorTipo();
      break;
    case 0:
      printf("Saindo...\n");
      break;
    default:
      printf("Opcao invalida.\n");
    }
  } while (opcao != 0);
  return 0;
}