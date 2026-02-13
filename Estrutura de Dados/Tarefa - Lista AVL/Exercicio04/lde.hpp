#ifndef LDE_H
#define LDE_H
#include <iostream>

namespace LDE {

    using namespace std;

    struct InfoUser {
        string nome;
        string codigo;
    };

    struct No {
        InfoUser info;
        No* eloA;
        No* eloP;
    };

    struct Lde {
        No* comeco;
        No* fim;
    };

    void inicializar(Lde& lista) {
        lista.comeco = NULL;
        lista.fim = NULL;
    }

    bool inserir(Lde& lista, InfoUser valor) {
        No* novo = new No;
        if (novo == NULL) return false;

        novo->info = valor;
        novo->eloA = NULL;
        novo->eloP = NULL;

        if (lista.comeco == NULL) {
            lista.comeco = novo;
            lista.fim = novo;
        }
        else {
            lista.fim->eloP = novo;
            novo->eloA = lista.fim;
            lista.fim = novo;
        }
        return true;
    }

    No* pesquisar(Lde& lista, InfoUser valor) {
        No* aux = lista.comeco;

        while (aux != NULL) {
            if (aux->info.codigo == valor.codigo) return aux;
            aux = aux->eloP;
        }
        return NULL;
    }

    bool retirar(Lde& lista, InfoUser valor) {
        if (lista.comeco == NULL) return false;
        No* aux = pesquisar(lista, valor);

        if (aux == NULL) return false;

        if (aux == lista.comeco) {
            if (aux == lista.fim) {
                lista.comeco = NULL;
                lista.fim = NULL;
            }
            else {
                lista.comeco = aux->eloP;
                lista.comeco->eloA = NULL;
            }
        }
        else if (aux == lista.fim) {
            lista.fim = aux->eloA;
            lista.fim->eloP = NULL;
        }
        else {
            No* ant = aux->eloA;
            No* prox = aux->eloP;
            ant->eloP = prox;
            prox->eloA = ant;
        }
        delete aux;
        return true;
    }

    void liberar(Lde& lista) {
        No* prox, * aux = lista.comeco;
        while (aux != NULL) {
            prox = aux->eloP;
            delete aux;
            aux = prox;
        }
    }

    void mostrarLista(Lde lista){
        No *aux = lista.comeco;
        while( aux != NULL ){
            cout << aux->info.nome << " -> " << aux->info.codigo << " | ";
            aux = aux->eloP;
        }
    }

}
#endif
