#include <iostream>
#include "fila.h"
#include "tads.h"
#include <ctime>
using namespace std;

int main(){

    srand(time(NULL));
    
    

    int qtdGuichesSocio = 0;
    int qtdGuichesNormal = 0;
    int cargaInicial = 0;
    int chegadaPorTempo = 0;
    int tempoSimulacao = 0;

    int opcao = 0;
    int a;

    do{ 
        cout<<"Digite as informações para a simulação abaixo"<<endl<<endl;
        cout << "Qtd. de guiches socio-torcedor: ";
        cin >> qtdGuichesSocio;

        cout << "Qtd. de guiches normal: ";
        cin >> qtdGuichesNormal;

        cout << "Qtd. de pessoas aguardando antes do inicio (carga inicial): ";
        cin >> cargaInicial;

        cout << "Qtd. de pessoas que chegam por unidade de tempo: ";
        cin >> chegadaPorTempo;

        cout << "Qtd. de unidades de tempo da simulacao: ";
        cin >> tempoSimulacao;
        

        system("clear");
        cout<<"Gerar simulação? (1/2)";
        cin>>a;

        switch (a) {
            case 1:
                Fila<guicheNormal> filaNormal;
                Fila<guicheSocio> filaSocio;
                iniciaFila(filaNormal);
                iniciaFila(filaSocio);

                montaFilaSocio(qtdGuichesSocio, filaSocio);
                montaFilaNormal(qtdGuichesNormal, filaNormal);

                for (int tempo = 1; tempo <= tempoSimulacao; tempo++) {
                    cin.get(); // espera ENTER

                    // 1. diminuir tempo de atendimento dos primeiros das filas
                    // 2. remover quem terminou atendimento
                    // 3. gerar novas pessoas
                    // 4. colocar cada pessoa na menor fila adequada
                    // 5. imprimir estado das filas
                }
                break;
            case 2:
                cout << "Adeus" << endl;
                opcao = 0;
            break;
            default:
                cout << "Esse comando não existe" << endl;
                opcao = 0;
        }



    } while(opcao != 0);


    
    return 0;
}