#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char logradouro[72];
    char bairro[72];
    char cidade[72];
    char uf[72];
    char sigla[2];
    char cep[8];
    char lixo[2];
} Endereco;

typedef struct {
    char cep[8];
    long posicao;
} Indice;

int compara(const void *a, const void *b)
{
    return strncmp(((Indice*)a)->cep, ((Indice*)b)->cep, 8);
}

int main()
{
    FILE *arquivo, *indice;
    Endereco e;
    Indice *vetor;

    long tamanho, quantidade, i;

    arquivo = fopen("cep.dat", "rb");

    if(arquivo == NULL)
    {
        printf("Erro ao abrir cep.dat\n");
        return 1;
    }

    fseek(arquivo, 0, SEEK_END);
    tamanho = ftell(arquivo);
    quantidade = tamanho / sizeof(Endereco);
    rewind(arquivo);

    vetor = malloc(quantidade * sizeof(Indice));

    if(vetor == NULL)
    {
        printf("Erro de memoria\n");
        return 1;
    }

    for(i = 0; i < quantidade; i++)
    {
        fread(&e, sizeof(Endereco), 1, arquivo);

        memcpy(vetor[i].cep, e.cep, 8);
        vetor[i].posicao = i;
    }

    fclose(arquivo);

    qsort(vetor, quantidade, sizeof(Indice), compara);

    indice = fopen("indice.dat", "wb");

    if(indice == NULL)
    {
        printf("Erro ao criar indice.dat\n");
        free(vetor);
        return 1;
    }

    fwrite(vetor, sizeof(Indice), quantidade, indice);

    fclose(indice);
    free(vetor);

    printf("Indice criado com sucesso!\n");

    return 0;
}
