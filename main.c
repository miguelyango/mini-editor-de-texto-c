#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "editor.h"

int main() {

    Ctrl editor;

    int opcao;
    char texto[TAM_TEXTO];

    inicializarEditor(&editor);

    printf("====================================\n");
    printf("       MINI-EDITOR DE TEXTO\n");
    printf("====================================\n");

    do {
        printf("\n1 - Inserir linha antes do cursor");
        printf("\n2 - Inserir linha depois do cursor");
        printf("\n3 - Mover cursor para cima");
        printf("\n4 - Mover cursor para baixo");
        printf("\n5 - Apagar linha actual");
        printf("\n6 - Editar linha actual");
        printf("\n7 - Duplicar linha");
        printf("\n8 - Trocar linhas adjacentes");
        printf("\n9 - Desfazer ultima operacao");
        printf("\n10 - Mostrar documento");
        printf("\n11 - Mostrar linha actual");
        printf("\n0 - Sair");

        printf("\n\nEscolha uma opcao: ");
        scanf("%d", &opcao);

        getchar();

        switch(opcao) {
            case 1:
            case 2:
                printf("Introduza o texto: ");
                fgets(texto, TAM_TEXTO, stdin);
                texto[strcspn(texto, "\n")] = '\0';
                if(inserirLinha(&editor, texto,
                    opcao == 1 ? INSERIR_ANTES : INSERIR_DEPOIS)) {
                    printf("Linha inserida com sucesso!\n");

                } else {

                    printf("Nao foi possivel inserir a linha.\n");

                }
                break;
            case 3:
                if(moverCima(&editor))
                    printf("Cursor movido para cima.\n");
                else
                    printf("Nao existe linha anterior.\n");

                break;
            case 4:
                if(moverBaixo(&editor))
                    printf("Cursor movido para baixo.\n");
                else
                    printf("Nao existe linha seguinte.\n");

                break;
            case 5:
                if(removerLinha(&editor))
                    printf("Linha removida com sucesso!\n");
                else
                    printf("Nao existe linha para remover.\n");
                break;
            case 6:
                printf("Introduza o novo texto: ");
                fgets(texto, TAM_TEXTO, stdin);
                texto[strcspn(texto, "\n")] = '\0';
                if(editarLinha(&editor, texto))
                    printf("Linha editada com sucesso!\n");
                else
                    printf("Nao foi possivel editar.\n");
                break;
            case 7:
                if(duplicarLinha(&editor))
                    printf("Linha duplicada com sucesso!\n");
                else
                    printf("Nao foi possivel duplicar.\n");

                break;
            case 8:
                if(trocarLinhas(&editor))
                    printf("Linhas trocadas com sucesso!\n");
                else
                    printf("Nao existe linha seguinte para trocar.\n");

                break;
            case 9:
                if(desfazer(&editor))
                    printf("Operacao desfeita com sucesso!\n");
                else
                    printf("Nao existem operacoes para desfazer.\n");

                break;
            case 10:
                printf("\n======= DOCUMENTO =======\n");
                imprimirDocumento(&editor);
                break;
            case 11:
                printf("\n======= LINHA ACTUAL =======\n");
                imprimirLinhaAtual(&editor);
                break;
            case 0:
                printf("\nA encerrar o editor...\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
        }

    } while(opcao != 0);

    destruirEditor(&editor);

    printf("Memoria libertada com sucesso!\n");

    return 0;
}
