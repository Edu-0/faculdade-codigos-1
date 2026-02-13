#include <iostream>
#include "avl.hpp"
using namespace std;

template <typename T>
No <T> * criar(No <T> *e, T valor, No <T> *d){
    No <T> *novo = new No<T>;
    novo->info = valor;
    novo->esq = e;
    novo->dir = d;
    return novo;
}

No <int> * primeira_arvore(){
    No <int> *raiz, *n1, *n2, *n3, *n4, *n5, *n6, *n7, *n8;

    n8 = criar<int>(NULL, 10, NULL);
    n1 = criar<int>(n8, 20, NULL);
    n2 = criar<int>(NULL, 35, NULL);
    n3 = criar<int>(NULL, 70, NULL);
    n4 = criar<int>(n2, 60, n3);
    n5 = criar<int>(NULL, 90, NULL);
    n6 = criar<int>(n1, 30, NULL);
    n7 = criar<int>(n4, 80, n5);
    raiz = criar<int>( n6, 40, n7 );
    return raiz;
}

template<typename T>
int calcularAlturaNew(No<T>* raiz) {

    if (raiz == nullptr) return 0;

    int alturaEsq = calcularAlturaNew(raiz->esq);
    int alturaDir = calcularAlturaNew(raiz->dir);

    if (alturaEsq > alturaDir)
        return 1 + alturaEsq;
    else
        return 1 + alturaDir;
}

template<typename T>
bool eh_avl(No<T> *raiz){
    if( raiz == NULL ) return true;
    int aE = calcularAlturaNew(raiz->esq);
    int aD = calcularAlturaNew(raiz->dir);
    if( aE-aD == 2 || aE-aD == -2 ) return false;

    return eh_avl(raiz->esq) && eh_avl(raiz->dir);
}

int main(){
    No <int> *raizA = NULL;
    inserir(raizA, 40);
    inserir(raizA, 30);
    inserir(raizA, 80);
    inserir(raizA, 20);
    inserir(raizA, 60);
    inserir(raizA, 90);
    inserir(raizA, 35);
    inserir(raizA, 70);

    if( eh_avl(raizA) )
        cout << endl << "Arvore A eh AVL";
    else
        cout << endl << "Arvore A NAO eh AVL";

    No <int> *raizB = primeira_arvore();
    if( eh_avl(raizB) )
        cout << endl << "Arvore B eh AVL";
    else
        cout << endl << "Arvore B NAO eh AVL";

    liberar(raizA);
    liberar(raizB);
    cout << endl;
}
