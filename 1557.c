/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Luiz Felipe Gonzaga
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 05/12/2026
Objetivo    : Imprimir matrizes seguindo a potência de base 2
Dificuldade : <<<Qual foi o principal desafio neste problema?>>> Formatação do beecrowd e 
relembrar que preciso fazer dois malloc para matriz dinâmica 
Uso de IA   : <<<Se usou, descreva brevemente o uso de IA na solução>>> IA usada para ajustar a formatação, não forneceu o código, apenas
indicou o que deveria ser feito.
-------------------------------------------------------------------------- */
#include<stdio.h>
#include<stdlib.h>

int main(){
    int n;

    while(scanf("%d",&n) && n!=0){
        int **m = malloc(n * sizeof(int *)); //o vetor de ponteiros guarda o tipo int*, por isso sizeof(int *)
        for(int i =0; i<n; i++){
            m[i] = malloc(n * sizeof(int)); //m[i] guarda só inteiros então ele tem sizeof(int)
            for(int j=0; j<n; j++){
                m[i][j] = 1 << (i+j);
            }
        }
        int maior = m[n-1][n-1];
        int T=0;
        while(maior > 0){
            maior /= 10;
            T++;
        }
        for(int i =0; i<n; i++){
            for(int j=0; j<n; j++){
                if(j>0) printf(" ");
                printf("%*d", T, m[i][j]);
            }
            printf("\n");
        }
        printf("\n");

        for(int i =0; i<n; i++) free(m[i]);
        free(m);
    }
    return 0;
}