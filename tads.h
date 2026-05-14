#include<iostream>
#include <cmath> 
using namespace std;

struct guicheNormal{
    int id;
    int qtdTempo;
};

struct guicheSocio{
    int id;
    int qtdTempo;
};

int calcularPorcentagem(int qtd, int porcentagem){
    float resultado = qtd * (porcentagem/100);

    return round(resultado);
}

template<typename TIPO>
void montaFilaNormal(int qtd, Fila<TIPO> &fila){
        guicheNormal novo;
        
        int qtd1 = calcularPorcentagem(qtd, 25);
        for (int i = 0; i < qtd1; i++) {
            novo.id = i + 1;
            novo.qtdTempo = 1;
            queue(fila, novo);
        }

        qtd1 = calcularPorcentagem(qtd, 30);
        for (int i = 0; i < qtd1; i++) {
            novo.id = i + 1;
            novo.qtdTempo = 2;
            queue(fila, novo);
        }

        qtd1 = calcularPorcentagem(qtd, 45);
        for (int i = 0; i < qtd1; i++) {
            novo.id = i + 1;
            novo.qtdTempo = 3;
            queue(fila, novo);
        }
    }

template<typename TIPO>
void montaFilaSocio(int qtd, Fila<TIPO> &fila){
        guicheSocio novo;
        
        int qtd1 = calcularPorcentagem(qtd, 85);
        for (int i = 0; i < qtd1; i++) {
            novo.id = i + 1;
            novo.qtdTempo = 1;
            queue(fila, novo);
        }

        qtd1 = calcularPorcentagem(qtd, 15);
        for (int i = 0; i < qtd1; i++) {
            novo.id = i + 1;
            novo.qtdTempo = 2;
            queue(fila, novo);
        }
}