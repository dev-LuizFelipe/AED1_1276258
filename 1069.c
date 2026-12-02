/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Luiz Felipe Gonzaga
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 2/12/2026
Objetivo    : Verificar abertura e fechamento de chaves  
Dificuldade : <<<Qual foi o principal desafio neste problema?>>> Tratar os casos extremos (fechamento
              sem abertura correspondente e chaves sobrando no fim)
Uso de IA   : <<<Se usou, descreva brevemente o uso de IA na solução>>> ajudou a estruturar a lógica central via perguntas sem entregar o código
e ajudou a localizar um bugs de depuração, além de dar dicas de como reaproveitar partes do exercício dos parênteses que é parecido
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no {
    char conteudo;
    struct no *prox;
} Tno;

void empilhar(char y, Tno *p);
int desempilhar(Tno *p);
int contar_diamantes(char s[], Tno *p);
void limpar(Tno *head);

int main() {
    Tno *head = malloc(sizeof(Tno));
    if (head == NULL) return 1;
    head->prox = NULL;

    int n;
    if (scanf("%d", &n) != 1) {
        free(head);
        return 0;
    }

    char s[1001];
    for (int i = 0; i < n; i++) {
        scanf("%1000s", s);
        int diamantes = contar_diamantes(s, head);
        printf("%d\n", diamantes);
        limpar(head);
    }

    free(head);
    return 0;
}

void empilhar(char y, Tno *p) { // empilha '<'
    Tno *novo = malloc(sizeof(Tno));
    if (novo == NULL) return;
    novo->conteudo = y;
    novo->prox = p->prox;
    p->prox = novo;
}

int desempilhar(Tno *p) { // retorna 0 se vazia, ou o código ASCII de '<'
    if (p->prox == NULL) return 0;

    Tno *lixo = p->prox;
    int x = lixo->conteudo;
    p->prox = lixo->prox;
    free(lixo);
    return x;
}

int contar_diamantes(char s[], Tno *p) { //o código empilha cada <, quando encontra > desempilha um < e soma +1 em diamantes
    int len = strlen(s);
    int diamantes = 0;

    for (int i = 0; i < len; i++) {
        if (s[i] == '<') {
            empilhar(s[i], p);
        } else if (s[i] == '>') {
            if (desempilhar(p) != 0) {
                diamantes++;
            }
        }
        // '.' ou qualquer outro caractere é ignorado
    }

    return diamantes;
}

void limpar(Tno *head) {
    Tno *p = head->prox;
    Tno *aux;

    while (p != NULL) {
        aux = p->prox;
        free(p);
        p = aux;
    }

    head->prox = NULL;
}