//VAMOS CRIAR UM PROGRAMA QUE COMPUTA A FUNÇÃO τ DE RAMANUJAN RECURSIVAMENTE

/*

A SEGUINTE FÓRMULA DEVIDO A RAMANUJAN PERMITE COMPUTAR A FUNÇÃO ARITMÉTICA τ(n) RECURSIVAMENTE:
(n-1)τ(n)=Σ{(-1)^(m+1)}[(2m+1)(n-1-(9/2)(m²+m))]τ(n-(1/2)(m²+m)), PARA m=1,..., b(n) COM
b(n)=|_(1/2)[√(8n-7)-1]_|.


PARA MAIORES INFORMAÇÕES: https://mathworld.wolfram.com/TauFunction.html


*/


//***************************************************************************************************************************************
//CABEÇALHO
#ifndef RAMANUJAN_TAU_FUNCTION_RECURSIVE_H
#define RAMANUJAN_TAU_FUNCTION_RECURSIVE_H
#include<stdlib.h>
#include<stdint.h>
#include<float.h>
#include<math.h>
#include<gmp.h>



//***************************************************************************************************************************************
//DECLARAÇÃO DE FUNÇÕES
void ramanujan_tau_function_recursive(mpz_t[], int);


//***************************************************************************************************************************************
//FUNÇÕES
//Função que computa a função τ(n) recursivamente
void ramanujan_tau_function_recursive(mpz_t tau_array[], int n){

  //Variáveis locais
  mpz_t tau, v1, v2, v3, v4;
  int64_t bi, m, i, c1, c2, arg;

  //Inicializando variáveis locais
  mpz_init(tau); mpz_init(v1); mpz_init(v2); mpz_init(v3); mpz_init(v4); 


  //Procedimentos
    //Ajuste do elemento inicial do array
    mpz_set_si(tau_array[0], 0); mpz_set_si(tau_array[1], 1);


    //Loop principal: computando a função τ(n) recursivamente
    for(i=2; i<=n; ++i){

      //Computando um limitante superior para o número de sumandos
      bi=(int64_t)floor((sqrt(8.0*i-7)-1)/2);
      mpz_set_si(tau, 0);


      //Loop secundário
      for(m=1; m<=bi; ++m){

        arg=i-((m*m+m)>>1);//arg=i-(1/2)(m²+m)
        c1=(m<<1)+1; //c1=2m+1
        c2=(i-1)-((9*(m*m+m))>>1);//c2=(i-1)-(9/2)(m²+m)

        mpz_set_si(v1, c1);
        mpz_set_si(v2, c2);
        mpz_set_si(v3, 1);

    
        mpz_mul(v3, v3, v1); mpz_mul(v3, v3, v2); mpz_mul(v4, v3, tau_array[arg]);
        if((m+1)&1) mpz_sub(tau, tau, v4);
        else mpz_add(tau, tau, v4);

      }


      //Ajuste final do resultado
      mpz_set_si(v1, (i-1));
      mpz_div(tau_array[i], tau, v1);


    }


  //Limpando o cachê de memória
  mpz_clear(tau); mpz_clear(v1); mpz_clear(v2); mpz_clear(v3); mpz_clear(v4); 

};

//***************************************************************************************************************************************
//FIM DO HEADER
#endif
