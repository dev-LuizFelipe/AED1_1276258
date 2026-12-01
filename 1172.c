/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Luiz Felipe Gonzaga
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 01/12/2026
Objetivo    : Ler 10 valores para um vetor, substituir o valor por 1 caso negativo (versão com aritmética de ponteiros).
Dificuldade : <<<Qual foi o principal desafio neste problema?>>> Revisar aritmética de ponteiros sem usar []
Uso de IA   : <<<Se usou, descreva brevemente o uso de IA na solução>>> IA usada para relembrar como fazer o acesso sem []
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main(){
    int *x = malloc(10 * sizeof(int));
    if(x == NULL) return 1;
    
    for(int i=0; i<10; i++){
        scanf("%d", x + i); //x + i é o endereço da posição i do vetor equivalente a &x[i]
        if(*(x + i) <= 0) *(x + i) = 1; // *(x + i) equivale a x[i] em: if(x[i] <= 0) x[i] = 1;
    }
    
    for(int i=0; i<10; i++){
        printf("X[%d] = %d\n",i , *(x + i)); //*(x + i) é equivalente a x[i]
    }
    free(x);
    
    return 0;
}