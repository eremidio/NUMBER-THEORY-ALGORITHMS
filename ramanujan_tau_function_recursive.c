//VAMOS CRIAR UM PROGRAMA PARA TESTAR AS ROTINAS CRIADAS NO ARQUIVO ramanujan_tau_function_recursive.h
//COMPILAR ESTE PROGRAMA COM O COMANDO: gcc -o ramanujan_tau_function_recursive ramanujan_tau_function_recursive.c -lm -lgmp -O2


//Cabeçalho
#include"ramanujan_tau_function_recursive.h"
#include<stdio.h>


//Função principal
int main(){

  //Variáveis locais
  int n;


  //Procedimentos
    //Recebendo input do usuário e alocando um array de mpz_t
    printf("[Inteiro] n: ");
    if(scanf("%d", &n)!=1) return 0;

    mpz_t* tau_array=(mpz_t*)malloc((n+1)*sizeof(mpz_t));
    for(int i=0; i<=n; ++i) mpz_init(tau_array[i]);
    if(tau_array==NULL) return 1;


    //Computando a função τ(n)
    ramanujan_tau_function_recursive(tau_array, n);

    printf("n                                        τ(n)\n");
    for(int j=1; j<=n; ++j)
      gmp_printf("%i                                        %Zd\n", j, tau_array[j]);

    
  
  //Limpando o cachê de memória
  for(int i=0; i<=n; ++i) mpz_clear(tau_array[i]);
  free(tau_array);


  //Finalizando a aplicação
  return 0;

}
