//VAMOS CRIAR UM PROGRAMA PARA TESTAR AS ROTINAS CRIADAS NO ARQUIVO chudnovsky_algorithm.h
//COMPILAR ESTE PROGRAMA COM COMANDO: gcc -o chudnovsky_algorithm chudnovsky_algorithm.c -lm -lgmp -O2


//Cabeçalho
#include"chudnovsky_algorithm.h"
#include<stdio.h>


//Função principal
int main(){

  //Variáveis locais
  int n;
  mpf_t pi;
  mpf_init2(pi, 524288);


  //Procedimento
    //Recebendo o input do usuário
    printf("[Inteiro - número de iterações do algoritmo] n: ");
    if(scanf("%d", &n)!=1) return 0;

    //Computando o número π
    chudnovsky_algorithm(pi, n);
    gmp_printf("π ≃ %.*Ff...\n", 150000/*precisão*/, pi);

    //Limpando o cachê de memória
    mpf_clear(pi);


  //Finalizando a aplicação
  return 0;

}

