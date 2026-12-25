//VAMOS CRIAR UM PROGRAMA QUE COMPUTA OS DÍGITOS DO NÚMERO π USANDO O ALGORITMO DE CHUDNOVSKY

/*

OS DÍGITOS DO NÚMERO π PODEM SER COMPUTADOS COM A SEGUINTE SÉRIE INFINITA DESCOBERTA POR D. E G. CHUDNOVSKY 
BASEADOS EM RESULTADOS PRÉVIOS DEVIDOS A RAMANUJAN:
1/π =  (√10005/4270934400) Σ [(-1)^k (6k!)(545140134k+13591409)]/[(3k!)(k!^3)(640320^{3k})] COM
k=0, 1, 2, 3, ...

A VALIDADE DESTA FÓRMULA ESTÁ ATRELADA A TEORIA DA MULTIPLICAÇÃO COMPLEXA (ESTUDO DE CURVAS ELÍPTICAS CUJO
ANÉIS DE ENDOMORFISMO SÃO MAIORES QUE O CONJUNTO DOS NÚMEROS INTEIROS), MAIS ESPECIFICAMENTE AO NÚMERO DE
HEEGNER -163 (NÚMEROS DE HEEGNER SÃO NÚMEROS INTEIROS d TAIS QUE O CORPO ALGÉBRICO QUADRÁTICO IMAGINÁRIO
Q(√-d) TEM NÚMERO DE CLASSE IGUAL A 1) E AO VALOR DA FUNÇÃO j-INVARIANTE j((1+i√163)/2)=-640320³ (A FUNÇÃO
j É UMA FORMA MODULAR QUE ESTABELECE UM ISOMORFISMO ENTRE CURVAS ELÍPTICAS DEFINIDAS SOBRE CORPOS
ALGÉBRICOS FECHADOS COMO O CONJUNTO NÚMEROS COMPLEXOS).


PARA MAIORES INFORMAÇÕES: https://en.wikipedia.org/wiki/Chudnovsky_algorithm
                          https://en.wikipedia.org/wiki/Heegner_number
                          https://en.wikipedia.org/wiki/J-invariant#Pi_formulas
                          https://en.wikipedia.org/wiki/Complex_multiplication

*/


//************************************************************************************************************
//CABEÇALHO
#ifndef CHUDNOVSKY_ALGORITHM_H
#define CHUDNOVSKY_ALGORITHM_H
#include<stdint.h>
#include<stdlib.h>
#include<stdio.h>
#include<gmp.h>


//************************************************************************************************************
//DECLARAÇÃO DE FUNÇÕES
void chudnovsky_algorithm(mpf_t, int);


//************************************************************************************************************
//FUNÇÕES
//Função que computa os dígitos do número π usando o algoritmo de Chudnovsky
void chudnovsky_algorithm(mpf_t pi, int n){

  //Variáveis locais
  mpz_t i1, i2, i3, i4;
  mpf_t sum, C, f1, f2, f3, f4;

  //Inicializando as variáveis locais
  mpz_init(i1); mpz_init(i2); mpz_init(i3); mpz_init(i4);
  mpf_init2(sum, 524288); mpf_init2(C, 524288);
  mpf_init2(f1, 524288); mpf_init2(f2, 524288); mpf_init2(f3, 524288); mpf_init2(f4, 524288);


  //Procedimentos
    //Cálculo da constante multiplicativa que aparece na fórmula
    mpf_set_d(f1, 10005.0); mpf_sqrt(f2, f1); mpf_set_d(f3, 4270934400.0);
    mpf_div(C, f2, f3);//C=√10005/4270934400

    //Inicialização de variáveis para a primeira iteração
    mpz_set_ui(i1, 1); //i1=(6k)!, para k=0
    mpz_set_ui(i3, 1); //i3=(3k)!(k!)^3, para k=0
    mpz_set_ui(i4, 1); //i4=640320^(3k), para k=0

    //Loop principal: computando os termos da soma
    mpf_set_ui(sum, 0);

    for(uint64_t k=0; k<=n; ++k){

      mpz_set_ui(i2, 545140134);
      mpz_mul_ui(i2, i2, k);
      mpz_add_ui(i2, i2, 13591409);

      mpf_set_z(f1, i1);
      mpf_set_z(f2, i2);
      mpf_set_z(f3, i3);
      mpf_set_z(f4, i4);

      mpf_mul(f1, f1, f2);
      mpf_div(f1, f1, f3);
      mpf_div(f1, f1, f4);

      //Atualizando a soma parcial
      if(k&1) mpf_sub(sum, sum, f1);
      else mpf_add(sum, sum, f1);

      //Atualização das variáveis para a próxima iteração
      if(k < n){

        //i1=(6k+6)! = (6k)!*(6k+1)...(6k+6)
        for(unsigned int j=1; j<=6; ++j) mpz_mul_ui(i1, i1, 6*k+j);

        //i3=(3k+3)!((k+1)!)^3= i3*(3k+1)*(3k+2)*(3k+3)*(k+1)^3
        for(unsigned int j=1; j<=3; ++j) mpz_mul_ui(i3, i3, 3*k+j);
        mpz_mul_ui(i3, i3, k+1);
        mpz_mul_ui(i3, i3, k+1);
        mpz_mul_ui(i3, i3, k+1);

        //i4=640320^(3k+3)
        mpz_mul_ui(i4, i4, 640320);
        mpz_mul_ui(i4, i4, 640320);
        mpz_mul_ui(i4, i4, 640320);

      }

    };//Fim do loop principal
      

  //Computando o valor de π e retornando o resultado
  mpf_mul(sum, sum, C);
  mpf_set_ui(f1, 1);
  mpf_div(pi, f1, sum);


  //Limpando o cachê de memória
  mpz_clear(i1); mpz_clear(i2);  mpz_clear(i3); mpz_clear(i4);
  mpf_clear(sum); mpf_clear(C);
  mpf_clear(f1); mpf_clear(f2); mpf_clear(f3); mpf_clear(f4);

};


//************************************************************************************************************
//FIM DO HEADER
#endif

