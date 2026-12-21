//VAMOS CRIAR UM PROGRAMA PARA TESTAR AS ROTINAS CRIADAS NO ARQUIVO convex_multiplication.h
//COMPILAR ESTE PROGRAMA COM O COMANDO: gcc -o convex_multiplication convex_multiplication.c -lm -O2


//Cabeçalho
#include"convex_multiplication.h"
#include<stdio.h>


//Função principal
int main(){

  //Variáveis locais
  int64_t a, b;
  int precision;


  //Procedimentos
    //Recebendo input do usuário
    printf("[inteiro - parcela 1] a (>0): ");
    if(scanf("%li", &a)!=1) return 0;

    printf("[inteiro - parcela 2] b (>0): ");
    if(scanf("%li", &b)!=1) return 0;

    printf("[inteiro - precisão] p (>0): ");
    if(scanf("%i", &precision)!=1) return 0;


    //Multiplicando dois números inteiros
    int64_t result=integer_multiplication(a, b, precision);
    printf("%lix%li=%li\n", a, b, result);


  //Finalizando a aplicação
  return 0;

}
