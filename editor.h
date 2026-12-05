#ifndef EDITOR_H
#define EDITOR_H

#include <stddef.h>

#define TAM_TEXTO 500
#define INSERIR_ANTES 1
#define INSERIR_DEPOIS 2

typedef struct no {
    char texto[TAM_TEXTO];
    struct no *ant;
    struct no *prox;
} Lista;

typedef struct historico Historico;

typedef struct controlo {
    Lista *inicio;
    Lista *cursor;
    Historico *historico;
} Ctrl;


void inicializarEditor(Ctrl *editor);
void destruirEditor(Ctrl *editor);

/* Operacoes do mini Editor de texto */
int inserirLinha(Ctrl *editor, const char *texto, int pos);
int moverCima(Ctrl *editor);
int moverBaixo(Ctrl *editor);
int removerLinha(Ctrl *editor);
int editarLinha(Ctrl *editor, const char *novoTexto);
int duplicarLinha(Ctrl *editor);
int trocarLinhas(Ctrl *editor);
int desfazer(Ctrl *editor);

/* Visualizar textos */
void imprimirDocumento(const Ctrl *editor);
void imprimirLinhaAtual(const Ctrl *editor);

#endif
