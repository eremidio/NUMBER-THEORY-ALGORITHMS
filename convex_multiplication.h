//VAMOS CRIAR UM PROGRAMA QUE MULTIPLICA NÚMEROS INTEIROS USANDO ARITMÉTICA DE PONTO FLUTUANTE VIA A PARAMETRIZAÇÃO DE FEYNMAN

/*
 
DADOS DOIS INTEIROS a E b, A COMBINAÇÃO CONVEXA DE a COM b É DEFINIDA PELA RELAÇÃO C(a, b) = ax+(1-x)b COM x RESTRITO AO INTERVALO
[0,1].

SEJA A FUNÇÃO M(a, b) DEFINIDA PELA RELA RELAÇÃO M(a, b)=[C(a, b)]⁻² =[ax+(1-x)b]⁻² COM a, b CONSTANTES. UM CÁLCULO SIMPLES INDICA
QUE A INTEGRAL DEFINIDA DESTA FUNÇÃO EM x NO INTERVALO [0,1] É IGUAL A (ab)⁻¹. TAL FATO PERMITE COMPUTAR O PRODUTO DE DOIS
INTEIROS VIA INTEGRAIS DEFINIDAS.

ESTE ALGORITMO - QUE É EXTREMAMENTE INEFICIENTE DO PONTO DE VISTA COMPUTACIONAL PARA MULTIPLICAÇÃO DE INTEIROS - É UM CASO 
PARTICULAR DAS CHAMADAS PARAMETRIZAÇÕES DE FEYNMAN QUE SÃO UTILIZADAS PARA AVALIAR DETERMINADAS INTEGRAIS QUE APARECEM EM CÁLCULOS
EM ELETRODINÂMICA QUÂNTICA.


PARA MAIORES REFERÊNCIAS: https://en.wikipedia.org/wiki/Feynman_parametrization
 
*/

//********************************************************************************************************************************
//CABEÇALHO
#ifndef CONVEX_MULTIPLICATION_H
#define CONVEX_MULTIPLICATION_H
#include<stdint.h>
#include<float.h>
#include<stdlib.h>
#include<math.h>


//CONSTANTES GLOBAIS
const double FEYNMAN_MULTIPLIER=10000000000.0;


//********************************************************************************************************************************
//DECLARAÇÃO DE FUNÇÕES
double inverse_square_convex_combination(int64_t, int64_t, double);
int64_t integer_multiplication(int64_t, int64_t, int);


//********************************************************************************************************************************
//FUNÇÕES
//Função que cálcula a função M(a, b) a menos de um fator multiplicativo
double inverse_square_convex_combination(int64_t a, int64_t b, double x){

  //Variáveis locais
  double result = FEYNMAN_MULTIPLIER/((a*x+(1-x)*b)*(a*x+(1-x)*b));

  //Resultado
  return result;

};


//Função que multiplica dois inteiros usando a parametrização de Feynman
int64_t integer_multiplication(int64_t a, int64_t b, int precision){

    //Variáveis locais
    const double upper=1, lower=0;
    double sum=0, step=0;


    //Procedimento
      //Cálculando o intervalo usado na regra do trapézio de integração 
      step=1.0/precision;

      //Loop principal: computando a integral definida via regra do trapézio
      for(double i=(lower+step); i<upper; i+=step)
          sum+=(2.0*inverse_square_convex_combination(a, b, i));

      //Incluindo contribuição dos extremos do intervalo
      sum+=(inverse_square_convex_combination(a, b, upper));
      sum+=(inverse_square_convex_combination(a, b, lower));


     //Ajuste do resultado final
     sum = (step*sum)/(2*FEYNMAN_MULTIPLIER);
 
 
     //Resultado 
    return (int64_t)round(1.0/sum);

};


//********************************************************************************************************************************
//FIM DO HEADER
#endif
