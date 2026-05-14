#include <iostream>
using namespace std;

template <typename TIPO>
struct Torcedor{
    TIPO dado;
    Torcedor<TIPO> *proximo;
};

template <typename TIPO>
struct Fila{
    Torcedor<TIPO> *inicio;
};

template <typename TIPO>
bool listaVazia(Fila<TIPO> &lista){ //Verifica se a lista esta vazia
    return (lista.inicio == 0);
}

template <typename TIPO>
void iniciaFila(Fila<TIPO> &lista){ //inicializa a lista
    lista.inicio = NULL;
}

template <typename TIPO>
void queue(Fila<TIPO> &lista, TIPO dado){ //insere no fim (Entra na fila)
    Torcedor<TIPO> *novo = new Torcedor<TIPO>;

    novo->dado = dado;
    novo->proximo = NULL;

    if(lista.inicio == NULL){
        lista.inicio = novo;
    }

    Torcedor<TIPO> *nav;

    nav = lista.inicio;
    while(nav->proximo != NULL){
        nav = nav->proximo;
    }
    nav->proximo = novo;
}

template <typename TIPO>
bool dequeue(Fila<TIPO> &lista){ //Remove no inicio (atende os clientes), sem retornar cliente atendido

    Torcedor<TIPO> *temp = lista.inicio;
    lista.inicio = lista.inicio->proximo;

    return temp;
    delete temp;
}

template <typename TIPO>
Torcedor<TIPO> dequeue(Fila<TIPO> &lista){ //Retorna o primeiro elemento (cliente)

    Fila<TIPO> *temp = lista.inicio;
    lista.inicio = lista.inicio->proximo;

    return temp;
    delete temp;
}




template <typename TIPO>
void imprimirLista(Fila<TIPO> lista){
    Torcedor<TIPO> *nav;

    nav->proximo = lista.inicio;
    while(nav->proximo != NULL){
        nav = nav->proximo;
        cout<<nav->dado<<endl<<endl;
    }
}