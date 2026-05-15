#include <iostream>
using namespace std;

#define TIPO_SOCIO 1
#define TIPO_NORMAL 2

struct Torcedor {
    int id;
    int tipo;
    int qtdTempo;
};

int calcularPorcentagem(int qtd, int porcentagem) {
    // Multiplica antes de dividir para evitar que porcentagem/100 vire zero
    // O +50 ajuda a arredondar o resultado
    return (qtd * porcentagem + 50) / 100;
}

int contarElementos(Fila<Torcedor> &fila) {
    int qtd = 0;

    // Começa pelo início da fila
    NoFila<Torcedor> *nav = fila.inicio;

    // Percorre todos os nós até chegar no fim
    while (nav != NULL) {
        qtd++;
        nav = nav->proximo;
    }

    return qtd;
}

int encontrarMenorFila(Fila<Torcedor> filas[], int qtdFilas) {
    // Se não existe guichê desse tipo, não há fila para escolher
    if (qtdFilas <= 0) {
        return -1;
    }

    // Assume que a primeira fila é a menor inicialmente
    int menorIndice = 0;
    int menorQtd = contarElementos(filas[0]);

    // Compara a primeira fila com todas as outras
    for (int i = 1; i < qtdFilas; i++) {
        int qtdAtual = contarElementos(filas[i]);

        // Se encontrar uma fila menor, guarda o índice dela
        if (qtdAtual < menorQtd) {
            menorQtd = qtdAtual;
            menorIndice = i;
        }
    }

    return menorIndice;
}

int gerarTempoSocio(int posicao, int total) {
    // Calcula quantos sócios terão tempo 1
    int qtdTempo1 = calcularPorcentagem(total, 85);

    // Os primeiros 85% recebem tempo 1
    if (posicao <= qtdTempo1) {
        return 1;
    }

    // O restante recebe tempo 2
    return 2;
}

int gerarTempoNormal(int posicao, int total) {
    // Calcula a divisão dos tempos dos torcedores normais
    int qtdTempo1 = calcularPorcentagem(total, 25);
    int qtdTempo2 = calcularPorcentagem(total, 30);

    // Primeiros 25% recebem tempo 1
    if (posicao <= qtdTempo1) {
        return 1;
    }

    // Próximos 30% recebem tempo 2
    if (posicao <= qtdTempo1 + qtdTempo2) {
        return 2;
    }

    // Restante recebe tempo 3
    return 3;
}

void inserirNaMenorFila(Fila<Torcedor> filas[], int qtdFilas, Torcedor torcedor) {
    // Procura a menor fila entre os guichês do tipo do torcedor
    int indice = encontrarMenorFila(filas, qtdFilas);

    // Se existir guichê disponível, insere o torcedor no final da menor fila
    if (indice != -1) {
        entrar_na_fila(filas[indice], torcedor);
    }
}

void distribuirTorcedores(
    int qtdPessoas,
    Fila<Torcedor> filasSocio[],
    int qtdGuichesSocio,
    Fila<Torcedor> filasNormal[],
    int qtdGuichesNormal,
    int &proximoId
) {
    // Divide a quantidade de pessoas entre sócios e normais
    int qtdSocio = calcularPorcentagem(qtdPessoas, 5);
    int qtdNormal = qtdPessoas - qtdSocio;

    // Cria e distribui os sócios
    for (int i = 1; i <= qtdSocio; i++) {
        Torcedor novo;

        novo.id = proximoId;
        novo.tipo = TIPO_SOCIO;
        novo.qtdTempo = gerarTempoSocio(i, qtdSocio);

        // Sócio entra na menor fila entre os guichês de sócio
        inserirNaMenorFila(filasSocio, qtdGuichesSocio, novo);

        proximoId++;
    }

    // Cria e distribui os torcedores normais
    for (int i = 1; i <= qtdNormal; i++) {
        Torcedor novo;

        novo.id = proximoId;
        novo.tipo = TIPO_NORMAL;
        novo.qtdTempo = gerarTempoNormal(i, qtdNormal);

        // Normal entra na menor fila entre os guichês normais
        inserirNaMenorFila(filasNormal, qtdGuichesNormal, novo);

        proximoId++;
    }
}

void imprimirTorcedor(Torcedor t) {
    // Mostra S para sócio e N para normal
    if (t.tipo == TIPO_SOCIO) {
        cout << "S";
    } else {
        cout << "N";
    }

    // Exemplo de saída: S1(2), N4(3)
    cout << t.id << "(" << t.qtdTempo << ")";
}

void imprimirUmaFila(Fila<Torcedor> &fila) {
    NoFila<Torcedor> *nav = fila.inicio;

    // Percorre a fila do início ao fim
    while (nav != NULL) {
        imprimirTorcedor(nav->dado);

        if (nav->proximo != NULL) {
            cout << " | ";
        }

        nav = nav->proximo;
    }

    // Se não imprimiu nada, a fila está vazia
    if (fila.inicio == NULL) {
        cout << " ";
    }
}

void imprimirFilasLadoALado(
    Fila<Torcedor> filasSocio[],
    int qtdGuichesSocio,
    Fila<Torcedor> filasNormal[],
    int qtdGuichesNormal
) {
    cout << endl;
    cout << "================ FILAS ================" << endl;

    cout << "---- GUICHES SOCIO ----" << endl;

    // Imprime cada guichê de sócio como uma fila separada
    for (int i = 0; i < qtdGuichesSocio; i++) {
        cout << "Socio " << i + 1 << " [" << contarElementos(filasSocio[i]) << "]: ";
        imprimirUmaFila(filasSocio[i]);
        cout << endl << endl;
    }

    cout << endl;

    cout << "---- GUICHES NORMAL ----" << endl;

    // Imprime cada guichê normal como uma fila separada
    for (int i = 0; i < qtdGuichesNormal; i++) {
        cout << "Normal " << i + 1 << " [" << contarElementos(filasNormal[i]) << "]: ";
        imprimirUmaFila(filasNormal[i]);
        cout << endl << endl;
    }

    cout << "=======================================" << endl;
}

void atualizarAtendimento(Fila<Torcedor> filas[], int qtdFilas) {
    // Cada guichê atende apenas o primeiro da sua fila
    for (int i = 0; i < qtdFilas; i++) {
        if (!filaVazia(filas[i])) {
            // Diminui uma unidade de tempo do primeiro torcedor
            filas[i].inicio->dado.qtdTempo--;

            // Se o tempo chegou a zero, o torcedor terminou o atendimento
            if (filas[i].inicio->dado.qtdTempo <= 0) {
                Torcedor removido;

                // Remove do início, respeitando FIFO
                dequeue(filas[i], removido);

                cout << "Atendido: ";

                if (removido.tipo == TIPO_SOCIO) {
                    cout << "Socio ";
                } else {
                    cout << "Normal ";
                }

                cout << removido.id << endl;
            }
        }
    }
}

int totalTorcedores(Fila<Torcedor> filas[], int qtdFilas) {
    int total = 0;

    // Soma a quantidade de torcedores de todas as filas
    for (int i = 0; i < qtdFilas; i++) {
        total = total + contarElementos(filas[i]);
    }

    return total;
}

void liberarTodasFilas(Fila<Torcedor> filas[], int qtdFilas) {
    // Libera todas as filas criadas para os guichês
    for (int i = 0; i < qtdFilas; i++) {
        liberarFila(filas[i]);
    }
}