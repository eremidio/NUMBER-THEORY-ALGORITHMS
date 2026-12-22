//VAMOS CRIAR UM PROGRAMA QUE IMPLEMENTA A FÓRMULA DE RAMANUJAN PARA CALCULAR O NÚMERO π

/*

A SEGUINTE FÓRMULA OBTIDA POR RAMANUJAN É ÚTIL PARA CALCULAR O NÚMERO π COM QUALQUER GRAU DE PRECISÃO
1/π = {(2√2)/99²} Σ[(4k)!/(k!^4)](26390k+1103)/(396^{4k})

AS CHAMADAS SÉRIES DE RAMANUJAN-SATO SÃO GENERALIZAÇÕES DESTE RESULTADO PARA SÉRIES DA FORMA:
1/π = Σs(k)(ak+b)/(c^{k}) PARA k=0, 1, 2, ...; ONDE s(k) É UMA SEQUÊNCIA DE INTEIROS SATISFAZENDO
ALGUMA RELAÇÃO DE RECORRÊNCIA E a, b, c CONSTANTES.

A EXISTÊNCIA DE TAIS SÉRIES ESTÁ DIRETAMENTE RELACIONADA À TEORIA DE FORMA MODULARES E DO GRUPO
MODULAR (MAIS ESPECIFICAMENTE DO SUBGRUPO CONGRUENTE Γ0). ALGORITMOS EXPLORANDO ESTAS CONEXÕES
PERMITEM A DESCOBERTA DE VARIÁS SÉRIES DESTE TIPO.


PARA MAIORES INFORMAÇÕES: https://en.wikipedia.org/wiki/Ramanujan%E2%80%93Sato_series#
                          https://en.wikipedia.org/wiki/Modular_form


*/


//*********************************************************************************************************************************
//CABEÇALHO
#ifndef RAMANUJAN_PI_FORMULA_H
#define RAMANUJAN_PI_FORMULA_H
#include<stdint.h>
#include<float.h>
#include<stdlib.h>
#include<stdio.h>
#include<gmp.h>


//*********************************************************************************************************************************
//DECLARAÇÃO DE FUNÇÕES
void ramanujan_pi_formula(mpf_t, int);


//*********************************************************************************************************************************
//FUNÇÕES
//Função que implementa a fórmula de Ramanujan para computar o número π
void ramanujan_pi_formula(mpf_t pi, int k){

  //Variáveis locais
  mpz_t fact, i1, i2, i3, i4;
  mpf_t C, inv_pi, num, den, sum, f1, f2, f3, f4;

  //Inicializando as variáveis locais
  mpz_init(fact); mpz_init(i1); mpz_init(i2); mpz_init(i3); mpz_init(i4);
  mpf_init2(C, 524288); mpf_init2(inv_pi, 524288); mpf_init2(num, 524288); mpf_init2(den, 524288); mpf_init2(sum, 524288);
  mpf_init2(f1, 524288); mpf_init2(f2, 524288); mpf_init2(f3, 524288); mpf_init2(f4, 524288);


  //Procedimentos
    //Calculando o fator constante que aparece na formula de Ramanujan
    mpf_set_d(f1, 8.0); mpf_sqrt(f2, f1);
    mpf_set_d(f3, 9801.0);
    mpf_div(C, f2, f3);
    mpf_set_d(sum, 0.0);


    //Computando o somatório da fórmula
    for(uint64_t i=0; i<=k; ++i){

      //Numerador
      mpz_fac_ui(fact, (i<<2)); mpz_set(i1, fact);//4i!
      mpz_set_ui(i2, 26390); mpz_set_ui(i3, i); mpz_mul(i2, i2, i3); mpz_set_ui(i4, 1103); mpz_add(i2, i2, i4);//26390i+1103
      mpf_set_z(f1, i1);  mpf_set_z(f2, i2); mpf_mul(num, f1, f2);


      //Denominador
      mpz_fac_ui(fact, i); //k!
      mpz_pow_ui(i1, fact, 4);//(k!^4)
      mpz_set_ui(i2, 396); mpz_pow_ui(i3, i2, (i<<2));//396^(4k)
      mpf_set_z(f1, i1);  mpf_set_z(f3, i3); mpf_mul(den, f1, f3);


      //Soma
      mpf_div(f4, num, den);
      mpf_add(sum, sum, f4);
      
    }


    //Computando o número π
    mpf_mul(inv_pi, C, sum);//π⁻¹
    mpf_set_d(f1, 1.0);
    mpf_div(pi, f1, inv_pi);


  //Limpando o cachê de memória
  mpz_clear(fact); mpz_clear(i1); mpz_clear(i2); mpz_clear(i3); mpz_clear(i4);
  mpf_clear(C); mpf_clear(inv_pi); mpf_clear(num); mpf_clear(den); mpf_clear(sum);
  mpf_clear(f1); mpf_clear(f2); mpf_clear(f3); mpf_clear(f4); 

};



//*********************************************************************************************************************************
//FIM DO HEADER
#endif
