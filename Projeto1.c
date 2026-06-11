/*
LAED1 - Projeto (Parte I) - Busca por padrao em sequencia
Alunos: Isaac Lucas Rodrigues &  Victor Aires Ferreira de Cerqueira
Data: 10/06/2026
*/

#include <stdio.h>
#include <stdlib.h>

/* 
  Valores de pixel:
    0   (preto):          1
    128 (vermelho/cinza): 2
    255 (branco):         3
    outro:                0  (fora do padrao)
*/
int mapearPixelParaTipo(int valorPixel) {
    if (valorPixel == 0)   return 1;
    if (valorPixel == 128) return 2;
    if (valorPixel == 255) return 3;
    return 0;
}

//NO
typedef struct Segmento {
    int tipo;              
    int quantidade;        // numero de pixels
    struct Segmento *prox;
} Segmento;

// Liberar memoria 
void liberarLista(Segmento *cabeca) {
    while (cabeca != NULL) {
        Segmento *proximo = cabeca->prox;
        free(cabeca);
        cabeca = proximo;
    }
}

// Cria e insere um novo NO no final da lista
void inserirNoFinal(Segmento **cabeca, Segmento **cauda,
                    int tipo, int quantidade) {
    Segmento *novo = (Segmento *)malloc(sizeof(Segmento));
    novo->tipo       = tipo;
    novo->quantidade = quantidade;
    novo->prox       = NULL;

    if (*cabeca == NULL) {
        *cabeca = *cauda = novo;   //Se a lista estava vazia
    } else {
        (*cauda)->prox = novo;     // encadeia no final 
        *cauda = novo;
    }
}

int main() {
    int n;
    scanf("%d", &n);

    /* 
     Leitura de pixels e construcao da lista
     Pixels seguidos com o mesmo tipo formam um unico
    */
    Segmento *cabeca   = NULL;
    Segmento *cauda    = NULL;
    int tipoAtual      = -1;   // tipo do segmento em construcao
    int contAtual      =  0;   /* Tamanho do segmento*/

    for (int i = 0; i < n; i++) {
        int valorPixel;
        scanf("%d", &valorPixel);
        int tipo = mapearPixelParaTipo(valorPixel);

        if (tipo == tipoAtual) {
            // Se for do mesmo tipo: apenas incrementa
            contAtual++;
        } else {
            // tipo diferente: salva o segmento anterior e inicia um novo 
            if (tipoAtual != -1) {
                inserirNoFinal(&cabeca, &cauda, tipoAtual, contAtual);
            }
            tipoAtual = tipo;
            contAtual = 1;
        }
    }
    // Salva o ultimo segmento que ficou em construcao 
    if (tipoAtual != -1) {
        inserirNoFinal(&cabeca, &cauda, tipoAtual, contAtual);
    }

    int tabelaDfa[5][4] = {
        /* estado 0 */ {0, 1, 0, 0},
        /* estado 1 */ {0, 1, 0, 2},
        /* estado 2 */ {0, 1, 3, 0},
        /* estado 3 */ {0, 1, 0, 4},
        /* estado 4 */ {0, 5, 0, 0}
    };

    // Percorre a lista
    int estadoAtual      = 0;
    int padraoEncontrado = 0;

    Segmento *segAtual = cabeca;
    while (segAtual != NULL && !padraoEncontrado) {
        int tipo = segAtual->tipo;

        //tipos desconhecidos resetam para estado 0 
        if (tipo >= 1 && tipo <= 3) {
            estadoAtual = tabelaDfa[estadoAtual][tipo];
        } else {
            estadoAtual = 0;
        }

        /*Estado 5 indica que o padrao foi reconhecido */
        if (estadoAtual == 5) {
            padraoEncontrado = 1;
        }

        segAtual = segAtual->prox;
    }

    //saída de dados
    if (padraoEncontrado) {
        printf("Resultado: Padrao encontrado.\n");
    } else {
        printf("Resultado: Padrao nao encontrado.\n");
    }

    liberarLista(cabeca);
    return 0;
}