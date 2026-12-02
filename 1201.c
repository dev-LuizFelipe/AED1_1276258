/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Luiz Felipe Gonzaga
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 02/12/2026
Objetivo    : Implementar uma árvore binária de busca de inteiros que processa
              comandos até o EOF: inserir (I), remover (R), pesquisar (P) e
              listar nos percursos infixa, prefixa e posfixa. Na remoção de nó
              com dois filhos, o antecessor (maior da subárvore esquerda)
              ocupa o lugar do nó removido.
Dificuldade : <<<Qual foi o principal desafio neste problema?>>> Escrever a remoção, tratando os três casos (folha, um filho e
              dois filhos)
Uso de IA   : <<<Se usou, descreva brevemente o uso de IA na solução>>> IA usada rascunhar a função remover e apontar erros no caso dos 
dois filhos, sem entregar o código pronto, além de ajudar a formatar a saída no estilo pedido pelo beecrowd. 
-------------------------------------------------------------------------- */
#include <stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct no{
    int conteudo;
    struct no *esq;
    struct no *dir;
} Tno;
void posfixa(Tno *r, int *primeiro);
void prefixa(Tno *r, int *primeiro);
void infixa(Tno *r, int *primeiro);
void limpar(Tno *r);
int pesquisar(Tno *raiz, int x);
Tno *criar_no(int x);
Tno *inserir (Tno *raiz, int x);
Tno *remover(Tno *raiz, int x);

int main(){
    Tno *raiz = NULL;
    char cmd[10];
    int x, primeiro;

    while(scanf("%s", cmd) != EOF){
        if(strcmp(cmd, "I") == 0){
            scanf("%d", &x);
            raiz = inserir(raiz, x);
        }
        else if(strcmp(cmd, "R") == 0){
            scanf("%d", &x);
            raiz = remover(raiz, x);
        }
        else if(strcmp(cmd, "P") == 0){
            scanf("%d", &x);
            if(pesquisar(raiz, x)) printf("%d existe\n", x);
            else printf("%d nao existe\n", x);
        }
        else if(strcmp(cmd, "INFIXA") == 0){
            primeiro = 1;
            infixa(raiz, &primeiro);
            printf("\n");
        }
        else if(strcmp(cmd, "PREFIXA") == 0){
            primeiro = 1;
            prefixa(raiz, &primeiro);
            printf("\n");
        }
        else if(strcmp(cmd, "POSFIXA") == 0){
            primeiro = 1;
            posfixa(raiz, &primeiro);
            printf("\n");
        }
    }

    limpar(raiz);
    return 0;
}

void posfixa(Tno *r, int *primeiro){
    if(r != NULL){
        posfixa(r->esq, primeiro);
        posfixa(r->dir, primeiro);
        if(!*primeiro) printf(" ");   // espaço antes, exceto do primeiro
        printf("%d", r->conteudo);
        *primeiro = 0;
    }
}

void prefixa(Tno *r, int *primeiro){
    if(r != NULL){
        if(!*primeiro) printf(" "); // espaço antes, exceto do primeiro
        printf("%d", r->conteudo);
        *primeiro = 0;
        prefixa(r->esq, primeiro);
        prefixa(r->dir, primeiro);
    }
}

void infixa(Tno *r, int *primeiro){
    if(r != NULL){
        infixa(r->esq, primeiro);
        if(!*primeiro) printf(" "); // espaço antes, exceto do primeiro
        printf("%d", r->conteudo);
        *primeiro = 0;
        infixa(r->dir, primeiro);
    }
}

void limpar(Tno *r) {
    if (r != NULL) {
        limpar(r->esq);
        limpar(r->dir);
        free(r);
    }
}

Tno *criar_no(int x){
    Tno *novo = malloc(sizeof(Tno));
    if(novo == NULL) return NULL;
    novo->conteudo = x;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

Tno *inserir (Tno *raiz, int x){
    if (raiz == NULL){
        return criar_no(x);
    }
    if (x < raiz->conteudo) raiz->esq = inserir(raiz->esq, x);
    else if(x > raiz->conteudo) raiz->dir = inserir(raiz->dir, x);
    return raiz;
}

int pesquisar(Tno *raiz, int x){
    if (raiz == NULL) return 0; //caso base
    if(x == raiz->conteudo) return 1; 
    else if(x < raiz->conteudo) return pesquisar(raiz->esq, x);
    else return pesquisar(raiz->dir, x);
}

Tno *remover(Tno *raiz, int x){
    if( raiz == NULL) return NULL;
    else if(x < raiz->conteudo) raiz->esq = remover(raiz->esq, x);
    else if(x > raiz->conteudo) raiz->dir = remover(raiz->dir, x);

    if(x == raiz->conteudo){
        if(raiz->esq == NULL && raiz->dir == NULL){
            free(raiz);
            return NULL;
        }
        else if(raiz->esq == NULL){
            Tno *filho = raiz->dir;
            free(raiz);
            return filho;
        }
        else if(raiz->dir == NULL){
            Tno *filho = raiz->esq;
            free(raiz);
            return filho;
        }
        else{
            // dois filhos: o antecessor (maior valor da esquerda) assume o lugar do nó.
            // Só olhamos a esquerda porque todo valor da esquerda é menor que a raiz,
            // e o maior deles ainda é menor que tudo o que está na direita (a BST se mantém).
            Tno *antecessor = raiz->esq;
            while(antecessor->dir != NULL) antecessor = antecessor->dir;
            raiz->conteudo = antecessor->conteudo;
            raiz->esq = remover(raiz->esq, antecessor->conteudo);
        }
    }
    return raiz;
}