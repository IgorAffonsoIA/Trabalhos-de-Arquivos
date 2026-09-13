#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_PARTES 8

typedef struct {
  char logradouro[72];
  char bairro[72];
  char cidade[72];
  char uf[72];
  char sigla[2];
  char cep[8];
  char lixo[2];
}
Endereco;

int compara(const void * a,
  const void * b) {
  return strncmp(((Endereco * ) a) -> cep,
    ((Endereco * ) b) -> cep, 8);
}

void intercala(char * arq1, char * arq2, char * saida) {
  FILE * a = fopen(arq1, "rb");
  FILE * b = fopen(arq2, "rb");
  FILE * s = fopen(saida, "wb");

  Endereco ea, eb;

  int temA = fread( & ea, sizeof(Endereco), 1, a);
  int temB = fread( & eb, sizeof(Endereco), 1, b);

  while (temA && temB) {
    if (compara( & ea, & eb) < 0) {
      fwrite( & ea, sizeof(Endereco), 1, s);
      temA = fread( & ea, sizeof(Endereco), 1, a);
    } else {
      fwrite( & eb, sizeof(Endereco), 1, s);
      temB = fread( & eb, sizeof(Endereco), 1, b);
    }
  }

  while (temA) {
    fwrite( & ea, sizeof(Endereco), 1, s);
    temA = fread( & ea, sizeof(Endereco), 1, a);
  }

  while (temB) {
    fwrite( & eb, sizeof(Endereco), 1, s);
    temB = fread( & eb, sizeof(Endereco), 1, b);
  }

  fclose(a);
  fclose(b);
  fclose(s);
}

int main() {
  FILE * arquivo;
  FILE * parte;

  Endereco * vetor;

  long total;
  long porParte;
  long quantidade;

  char atual[NUM_PARTES][30];
  char proximo[NUM_PARTES][30];

  int i, j;
  int qtdArquivos;
  int etapa = 1;

  arquivo = fopen("cep.dat", "rb");

  if (arquivo == NULL) {
    printf("Erro ao abrir arquivo.\n");
    return 1;
  }

  fseek(arquivo, 0, SEEK_END);
  total = ftell(arquivo) / sizeof(Endereco);
  rewind(arquivo);

  porParte = total / NUM_PARTES;

  for (i = 0; i < NUM_PARTES; i++) {
    quantidade = porParte;

    if (i == NUM_PARTES - 1)
      quantidade += total % NUM_PARTES;

    vetor = malloc(quantidade * sizeof(Endereco));

    fread(vetor, sizeof(Endereco), quantidade, arquivo);

    qsort(vetor, quantidade, sizeof(Endereco), compara);

    sprintf(atual[i], "parte%d.dat", i + 1);

    parte = fopen(atual[i], "wb");

    fwrite(vetor, sizeof(Endereco), quantidade, parte);

    fclose(parte);
    free(vetor);
  }

  fclose(arquivo);

  qtdArquivos = NUM_PARTES;

  while (qtdArquivos > 1) {
    j = 0;

    for (i = 0; i < qtdArquivos; i += 2) {
      if (i + 1 < qtdArquivos) {
        sprintf(proximo[j], "temp_%d_%d.dat", etapa, j);

        intercala(
          atual[i],
          atual[i + 1],
          proximo[j]
        );

        remove(atual[i]);
        remove(atual[i + 1]);
      } else {
        strcpy(proximo[j], atual[i]);
      }

      j++;
    }

    qtdArquivos = j;

    for (i = 0; i < qtdArquivos; i++)
      strcpy(atual[i], proximo[i]);

    etapa++;
  }

  remove("cep_ordenado.dat");

  rename(
    atual[0],
    "cep_ordenado.dat"
  );

  printf("Arquivo cep_ordenado.dat criado.\n");

  return 0;
}
