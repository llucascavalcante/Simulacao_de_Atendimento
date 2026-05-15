#include <iostream>
using namespace std;

template <typename TIPO>
struct NoFila {
    TIPO dado;
    NoFila<TIPO> *proximo;
};

template <typename TIPO>
struct Fila {
    NoFila<TIPO> *inicio;
};

template <typename TIPO>
void inicializaFila(Fila<TIPO> &fila) {
    // Toda fila começa vazia, então o início aponta para NULL
    fila.inicio = NULL;
}

template <typename TIPO>
bool filaVazia(Fila<TIPO> &fila) {
    // Se o início é NULL, não existe nenhum nó na fila
    return fila.inicio == NULL;
}

template <typename TIPO>
void queue(Fila<TIPO> &fila, TIPO dado) {
    // Cria um novo nó dinamicamente
    NoFila<TIPO> *novo = new NoFila<TIPO>;

    // Guarda o dado recebido dentro do nó
    novo->dado = dado;

    // Como será o último da fila, o próximo dele é NULL
    novo->proximo = NULL;

    // Caso a fila esteja vazia, o novo nó vira o primeiro
    if (fila.inicio == NULL) {
        fila.inicio = novo;
        return;
    }

    // Percorre a fila até encontrar o último nó
    NoFila<TIPO> *nav = fila.inicio;

    while (nav->proximo != NULL) {
        nav = nav->proximo;
    }

    // Liga o último nó antigo ao novo nó
    nav->proximo = novo;
}

template <typename TIPO>
void entrar_na_fila(Fila<TIPO> &fila, TIPO dado) {
    // Apenas chama queue, pois entrar na fila significa inserir no final
    queue(fila, dado);
}

template <typename TIPO>
bool dequeue(Fila<TIPO> &fila, TIPO &removido) {
    // Não pode remover de uma fila vazia
    if (fila.inicio == NULL) {
        return false;
    }

    // Guarda o primeiro nó para poder removê-lo depois
    NoFila<TIPO> *temp = fila.inicio;

    // Copia o dado removido para fora da função
    removido = temp->dado;

    // O início da fila passa a ser o segundo nó
    fila.inicio = fila.inicio->proximo;

    // Libera a memória do nó removido
    delete temp;

    return true;
}

template <typename TIPO>
bool atender(Fila<TIPO> &fila, TIPO &removido) {
    // Atender é remover o primeiro da fila
    return dequeue(fila, removido);
}

template <typename TIPO>
bool primeiro(Fila<TIPO> &fila, TIPO &dado) {
    // Não existe primeiro elemento em fila vazia
    if (fila.inicio == NULL) {
        return false;
    }

    // Retorna o dado do primeiro nó sem remover
    dado = fila.inicio->dado;

    return true;
}

template <typename TIPO>
void liberarFila(Fila<TIPO> &fila) {
    TIPO removido;

    // Remove todos os nós para evitar vazamento de memória
    while (!filaVazia(fila)) {
        dequeue(fila, removido);
    }
}