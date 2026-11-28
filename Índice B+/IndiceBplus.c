#include <stdio.h>
#include "bplus.h"

typedef struct {
    char logradouro[72];
    char bairro[72];
    char cidade[72];
    char estado[72];
    char sigla[2];
    char cep[8];
    char lixo[2];
} Endereco;

int main(void) {

    FILE *f = fopen("cep.dat", "rb");

    if (f == NULL) {
        printf("Erro ao abrir cep.dat.\n");
        return 1;
    }

    if (!bp_create_if_not_exists("cep-bplus.dat", 8, 300)) {
        printf("Erro ao criar indice.\n");
        fclose(f);
        return 1;
    }

    BP_TREE *t = bp_open("cep-bplus.dat");

    if (t == NULL) {
        fclose(f);
        remove("cep-bplus.dat");
        return 1;
    }

    Endereco e;

    unsigned long posicao = 0;
    unsigned long quantidade = 0;
    unsigned long duplicados = 0;
    unsigned long valor;

    size_t lidos;
    int erro = 0;

    while ((lidos = fread(&e, 1, sizeof(Endereco), f))
           == sizeof(Endereco)) {

        if (bp_insert(t, e.cep, posicao)) {
            quantidade++;
        }
        else if (bp_find(t, e.cep, &valor) 
                 && valor < posicao) {
            duplicados++;
        }
        else {
            erro = 1;
            break;
        }

        posicao += sizeof(Endereco);
    }

    if (ferror(f) || lidos != 0)
        erro = 1;

    bp_close(t);
    fclose(f);

    if (erro) {
        remove("cep-bplus.dat");
        printf("Erro ao construir o indice.\n");
        return 1;
    }

    printf("Indice criado com sucesso!\n");
    printf("CEPs indexados: %lu\n", quantidade);
    printf("CEPs duplicados ignorados: %lu\n", duplicados);

    return 0;
}
