#include "editor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct historico {
    Lista *inicio;
    size_t indiceCursor; 
    struct historico *prox;
};

static void libertarLista(Lista *inicio)
{
    while (inicio != NULL) {
        Lista *seguinte = inicio->prox;
        free(inicio);
        inicio = seguinte;
    }
}

static Lista *copiarLista(const Lista *origem, size_t *indiceCursor,
                          const Lista *cursorOriginal)
{
    Lista *novaInicio = NULL;
    Lista *ultimo = NULL;
    size_t indice = 0;
    *indiceCursor = (size_t)-1;

    while (origem != NULL) {
        Lista *novo = (Lista *)malloc(sizeof(Lista));
        if (novo == NULL) {
            libertarLista(novaInicio);
            return NULL;
        }

        memcpy(novo->texto, origem->texto, sizeof(novo->texto));
        novo->ant = ultimo;
        novo->prox = NULL;

        if (ultimo != NULL)
            ultimo->prox = novo;
        else
            novaInicio = novo;

        if (origem == cursorOriginal)
            *indiceCursor = indice;

        ultimo = novo;
        origem = origem->prox;
        indice++;
    }

    return novaInicio;
}

static Lista *obterNo(Lista *inicio, size_t indice)
{
    size_t i = 0;
    while (inicio != NULL && i < indice) {
        inicio = inicio->prox;
        i++;
    }
    return inicio;
}

static int guardarEstado(Ctrl *editor)
{
    Historico *h;
    size_t indice;
    Lista *copia;

    h = (Historico *)malloc(sizeof(Historico));
    if (h == NULL)
        return 0;

    copia = copiarLista(editor->inicio, &indice, editor->cursor);
    if (editor->inicio != NULL && copia == NULL) {
        free(h);
        return 0;
    }

    h->inicio = copia;
    h->indiceCursor = indice;
    h->prox = editor->historico;
    editor->historico = h;
    return 1;
}

void inicializarEditor(Ctrl *editor)
{
    if (editor == NULL)
        return;

    editor->inicio = NULL;
    editor->cursor = NULL;
    editor->historico = NULL;
}

void destruirEditor(Ctrl *editor)
{
    if (editor == NULL)
        return;

    libertarLista(editor->inicio);
    editor->inicio = NULL;
    editor->cursor = NULL;

    while (editor->historico != NULL) {
        Historico *h = editor->historico;
        editor->historico = h->prox;
        libertarLista(h->inicio);
        free(h);
    }
}

int inserirLinha(Ctrl *editor, const char *texto, int pos)
{

    if (editor == NULL || texto == NULL ||
        (pos != INSERIR_ANTES && pos != INSERIR_DEPOIS))
        return 0;

    if (strlen(texto) >= TAM_TEXTO)
        return 0;

    if (editor->inicio != NULL && editor->cursor == NULL)
        return 0;

    if (!guardarEstado(editor))
        return 0;

    Lista *novo = (Lista *)malloc(sizeof(Lista));
    if (novo == NULL) {
        (void)desfazer(editor);
        return 0;
    }

    strcpy(novo->texto, texto);

    if (editor->inicio == NULL) {
        novo->ant = NULL;
        novo->prox = NULL;
        editor->inicio = novo;
        editor->cursor = novo;
        return 1;
    }

    if (pos == INSERIR_ANTES) {
        novo->prox = editor->cursor;
        novo->ant = editor->cursor->ant;

        if (editor->cursor->ant != NULL)
            editor->cursor->ant->prox = novo;
        else
            editor->inicio = novo;

        editor->cursor->ant = novo;
    } else {
        novo->ant = editor->cursor;
        novo->prox = editor->cursor->prox;

        if (editor->cursor->prox != NULL)
            editor->cursor->prox->ant = novo;

        editor->cursor->prox = novo;
    }

    editor->cursor = novo;
    return 1;
}

int moverCima(Ctrl *editor)
{
    if (editor == NULL || editor->cursor == NULL ||
        editor->cursor->ant == NULL)
        return 0;

    if (!guardarEstado(editor))
        return 0;

    editor->cursor = editor->cursor->ant;
    return 1;
}

int moverBaixo(Ctrl *editor)
{
    if (editor == NULL || editor->cursor == NULL ||
        editor->cursor->prox == NULL)
        return 0;

    if (!guardarEstado(editor))
        return 0;

    editor->cursor = editor->cursor->prox;
    return 1;
}

int removerLinha(Ctrl *editor)
{
    Lista *aux;
    Lista *anterior;
    Lista *seguinte;

    if (editor == NULL || editor->cursor == NULL)
        return 0;

    if (!guardarEstado(editor))
        return 0;

    aux = editor->cursor;
    anterior = aux->ant;
    seguinte = aux->prox;

    editor->cursor = (seguinte != NULL) ? seguinte : anterior;

    if (anterior != NULL)
        anterior->prox = seguinte;
    else
        editor->inicio = seguinte;

    if (seguinte != NULL)
        seguinte->ant = anterior;

    free(aux);
    return 1;
}

int editarLinha(Ctrl *editor, const char *novoTexto)
{
    if (editor == NULL || editor->cursor == NULL || novoTexto == NULL)
        return 0;

    if (strlen(novoTexto) >= TAM_TEXTO)
        return 0;

    if (!guardarEstado(editor))
        return 0;

    strcpy(editor->cursor->texto, novoTexto);
    return 1;
}

int duplicarLinha(Ctrl *editor)
{
    Lista *novo;

    if (editor == NULL || editor->cursor == NULL)
        return 0;

    if (!guardarEstado(editor))
        return 0;

    novo = (Lista *)malloc(sizeof(Lista));
    if (novo == NULL) {
        (void)desfazer(editor);
        return 0;
    }

    strcpy(novo->texto, editor->cursor->texto);
    novo->ant = editor->cursor;
    novo->prox = editor->cursor->prox;

    if (novo->prox != NULL)
        novo->prox->ant = novo;

    editor->cursor->prox = novo;
    editor->cursor = novo;
    return 1;
}

int trocarLinhas(Ctrl *editor)
{
    Lista *atual;
    Lista *seguinte;
    Lista *anterior;
    Lista *posterior;

    if (editor == NULL || editor->cursor == NULL ||
        editor->cursor->prox == NULL)
        return 0;

    if (!guardarEstado(editor))
        return 0;

    atual = editor->cursor;
    seguinte = atual->prox;
    anterior = atual->ant;
    posterior = seguinte->prox;

    if (anterior != NULL)
        anterior->prox = seguinte;
    else
        editor->inicio = seguinte;

    seguinte->ant = anterior;
    seguinte->prox = atual;
    atual->ant = seguinte;
    atual->prox = posterior;

    if (posterior != NULL)
        posterior->ant = atual;

    return 1;
}

int desfazer(Ctrl *editor)
{
    Historico *h;

    if (editor == NULL || editor->historico == NULL)
        return 0;

    h = editor->historico;
    editor->historico = h->prox;

    libertarLista(editor->inicio);
    editor->inicio = h->inicio;
    editor->cursor = (h->indiceCursor == (size_t)-1)
                         ? NULL
                         : obterNo(editor->inicio, h->indiceCursor);

    h->inicio = NULL;
    free(h);
    return 1;
}

void imprimirDocumento(const Ctrl *editor)
{
    const Lista *atual;
    size_t numero = 1;

    if (editor == NULL) {
        printf("Editor inexistente.\n");
        return;
    }

    if (editor->inicio == NULL) {
        printf("Documento vazio.\n");
        return;
    }

    for (atual = editor->inicio; atual != NULL; atual = atual->prox) {
        printf("%zu. %s", numero++, atual->texto);
        if (atual == editor->cursor)
            printf("  <-- cursor");
        putchar('\n');
    }
}

void imprimirLinhaAtual(const Ctrl *editor)
{
    if (editor == NULL || editor->cursor == NULL) {
        printf("Nao existe linha atual.\n");
        return;
    }

    printf("%s\n", editor->cursor->texto);
}
