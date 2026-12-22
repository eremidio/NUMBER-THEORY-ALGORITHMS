//VAMOS CRIAR UM PROGRAMA PARA TESTAR AS ROTINAS CRIADAS NO ARQUIVO ramanujan_pi_formula.h
//COMPILAR ESTE PROGRAMA COM O COMANDO: gcc -o ramanujan_pi_formula ramanujan_pi_formula.c -lm -lgmp -O2


//Cabeçalho
#include"ramanujan_pi_formula.h"


//Função principal
int main(){

  //Variáveis locais
  int k;
  mpf_t pi;
  mpf_init2(pi, 524288);


  //Procedimento
    //Recebendo o input do usuário
    printf("[Inteiro - número de iterações do algoritmo] n: ");
    if(scanf("%d", &k)!=1);

    //Computando a razão de ouro
    ramanujan_pi_formula(pi, k);
    gmp_printf("π ≃ %.*Ff...\n", (6*k)/*precisão*/, pi);

    //Limpando o cachê de memória
    mpf_clear(pi);


  //Finalizando a aplicação
  return 0;

}

