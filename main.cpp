#include <iostream>
#include "fila.hpp"
#include "tads.hpp"
using namespace std;

#define MAX_GUICHES 50

int main() {
    // Cada posição do vetor representa uma fila de um guichê
    Fila<Torcedor> filasSocio[MAX_GUICHES];
    Fila<Torcedor> filasNormal[MAX_GUICHES];

    int qtdGuichesSocio;
    int qtdGuichesNormal;
    int cargaInicial;
    int chegadaPorTempo;
    int tempoSimulacao;
    int proximoId = 1;

    cout << "Qtd. de guiches socio-torcedor: ";
    cin >> qtdGuichesSocio;

    cout << "Qtd. de guiches normal: ";
    cin >> qtdGuichesNormal;

    cout << "Qtd. de pessoas na carga inicial: ";
    cin >> cargaInicial;

    cout << "Qtd. de pessoas que chegam por unidade de tempo: ";
    cin >> chegadaPorTempo;

    cout << "Qtd. de unidades de tempo da simulacao: ";
    cin >> tempoSimulacao;

    // Limita a quantidade para não passar do tamanho do vetor fixo
    if (qtdGuichesSocio > MAX_GUICHES) {
        qtdGuichesSocio = MAX_GUICHES;
    }

    if (qtdGuichesNormal > MAX_GUICHES) {
        qtdGuichesNormal = MAX_GUICHES;
    }

    // Inicializa todas as filas dos guichês de sócio
    for (int i = 0; i < qtdGuichesSocio; i++) {
        inicializaFila(filasSocio[i]);
    }

    // Inicializa todas as filas dos guichês normais
    for (int i = 0; i < qtdGuichesNormal; i++) {
        inicializaFila(filasNormal[i]);
    }

    // Distribui a carga inicial antes da simulação começar
    distribuirTorcedores(
        cargaInicial,
        filasSocio,
        qtdGuichesSocio,
        filasNormal,
        qtdGuichesNormal,
        proximoId
    );

    // Limpa o ENTER que ficou no buffer depois do cin
    cin.ignore();

    // Mostra o estado inicial das filas
    imprimirFilasLadoALado(
        filasSocio,
        qtdGuichesSocio,
        filasNormal,
        qtdGuichesNormal
    );

    // Laço principal da simulação
    for (int tempo = 1; tempo <= tempoSimulacao; tempo++) {
        cout << endl;
        cout << "Pressione ENTER para passar para a unidade de tempo " << tempo << "...";
        cin.get();

        cout << endl << "Unidade de tempo: " << tempo << endl;

        // Primeiro os atendimentos em andamento avançam
        atualizarAtendimento(filasSocio, qtdGuichesSocio);
        atualizarAtendimento(filasNormal, qtdGuichesNormal);

        // Depois novas pessoas chegam e escolhem a menor fila
        distribuirTorcedores(
            chegadaPorTempo,
            filasSocio,
            qtdGuichesSocio,
            filasNormal,
            qtdGuichesNormal,
            proximoId
        );

        // Mostra as filas atualizadas após essa unidade de tempo
        imprimirFilasLadoALado(
            filasSocio,
            qtdGuichesSocio,
            filasNormal,
            qtdGuichesNormal
        );
    }

    // Soma todos os torcedores que ainda ficaram esperando
    int totalFinal = totalTorcedores(filasSocio, qtdGuichesSocio)
                  + totalTorcedores(filasNormal, qtdGuichesNormal);

    int totalFilas = qtdGuichesSocio + qtdGuichesNormal;

    cout << endl;
    cout << "=========== RESULTADO FINAL ===========" << endl;

    // Calcula a média de torcedores esperando por fila
    if (totalFilas > 0) {
        float media = (float) totalFinal / totalFilas;

        cout << "Total de torcedores esperando: " << totalFinal << endl;
        cout << "Media de torcedores esperando por fila: " << media << endl;
    } else {
        cout << "Nenhum guiche foi criado." << endl;
    }

    // Libera a memória dinâmica usada pelos nós das filas
    liberarTodasFilas(filasSocio, qtdGuichesSocio);
    liberarTodasFilas(filasNormal, qtdGuichesNormal);

    return 0;
}