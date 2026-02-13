#include <iostream>
using namespace std;

template <typename T>
struct No{
    T info;
    No <T> *esq=NULL, *dir=NULL;
};

template <typename T>
No <T> * criar(No <T> *e, T valor, No <T> *d){
    No <T> *novo = new No<T>;
    novo->info = valor;
    novo->esq = e;
    novo->dir = d;
    return novo;
}

template <typename T>
No <T> * arvore01(){
    No <T> *raiz, *n1, *n2, *n3, *n4, *n5, *n6, *n7, *n8, *n9;

    n9 = criar<T>( NULL, 'G', NULL );
    n8 = criar<T>( NULL, 'A', NULL );
    n7 = criar<T>( NULL, 'D', NULL );
    n6 = criar<T>( NULL, 'H', NULL );
    n5 = criar<T>( n8, 'E', n9 );
    n4 = criar<T>( n7, 'J', NULL );
    n3 = criar<T>( n6, 'C', NULL );
    n2 = criar<T>( NULL, 'I', n5 );
    n1 = criar<T>( n3, 'F', n4 );
    raiz = criar<T>( n1, 'B', n2 );
}

template <typename T>
void prefixado( No <T> *raiz ){
    if(raiz == NULL) return;
    cout << raiz->info << " ";
    prefixado(raiz->esq);
    prefixado(raiz->dir);
}

template <typename T>
void infixado( No <T> *raiz ){
    if(raiz == NULL) return;
    infixado(raiz->esq);
    cout << raiz->info << " ";
    infixado(raiz->dir);
}

template <typename T>
void posfixado( No <T> *raiz ){
    if(raiz == NULL) return;
    posfixado(raiz->esq);
    posfixado(raiz->dir);
    cout << raiz->info << " ";
}

template <typename T>
void liberar( No <T> *raiz ){
    if(raiz == NULL) return;
    liberar(raiz->esq);
    liberar(raiz->dir);
    delete raiz;
}



