#include <iostream>
#include "lde.hpp"
using namespace std;

template <typename T>
struct No{
    T info;
    int alt;
    LDE::No *indice = nullptr;
    No <T> *esq=NULL, *dir=NULL;
};

template <typename T>
int altura(No <T> *raiz){
    return (raiz == NULL) ? 0 : raiz->alt;
}

template <typename T>
int calcular_altura(No <T> *raiz){
    int aE = altura(raiz->esq);
    int aD = altura(raiz->dir);
    return (aE > aD) ? aE+1 : aD+1;
}

template <typename T>
No <T> *rotacao_simples_esquerda(No <T> *k){
    No <T> *y = k->dir;
    No <T> *t2 = y->esq;

    k->dir = t2;
    y->esq = k;
    k->alt = calcular_altura(k);
    y->alt = calcular_altura(y);

    cout << "RSE (" << k->info << ")" << endl;
    return y;
}

template <typename T>
No <T> *rotacao_dupla_esquerda(No <T> *k){
    No <T> *y = k->dir;
    No <T> *z = y->esq;
    No <T> *t2 = z->esq;
    No <T> *t3 = z->dir;

    k->dir = t2;
    y->esq = t3;
    z->esq = k;
    z->dir = y;
    k->alt = calcular_altura(k);
    y->alt = calcular_altura(y);
    z->alt = calcular_altura(z);

    cout << "RDE (" << k->info << ")" << endl;
    return z;
}

template <typename T>
No <T> *rotacao_simples_direita(No <T> *k){
    No <T> *x = k->esq;
    No <T> *t2 = x->dir;

    x->dir = k;
    k->esq = t2;
    k->alt = calcular_altura(k);
    x->alt = calcular_altura(x);

    cout << "RSD (" << k->info << ")" << endl;
    return x;
}

template <typename T>
No <T> *rotacao_dupla_direita(No <T> *k){
    No <T> *x = k->esq;
    No <T> *w = x->dir;
    No <T> *t2 = w->esq;
    No <T> *t3 = w->dir;

    x->dir = t2;
    k->esq = t3;
    w->esq = x;
    w->dir = k;
    x->alt = calcular_altura(x);
    k->alt = calcular_altura(k);
    w->alt = calcular_altura(w);

    cout << "RDD (" << k->info << ")" << endl;
    return w;
}

template <typename T>
No <T> *rotacao_avl(No <T> *k){
    if( altura(k->esq) > altura(k->dir)){
        No <T> *x = k->esq;
        if( altura(x->esq) >= altura(x->dir) )
            return rotacao_simples_direita(k);
        else
            return rotacao_dupla_direita(k);
    }
    else{
        No <T> *y = k->dir;
        if( altura(y->dir) >= altura(y->esq) )
            return rotacao_simples_esquerda(k);
        else
            return rotacao_dupla_esquerda(k);
    }
}

template <typename T>
bool inserir( No <T> *&raiz, T dado, LDE::Lde &lista ){
    bool flag;
    if( raiz == NULL ){
        No <T> *novo = new No<T>;
        if( novo == NULL ) return false;
        novo->info = dado;
        novo->alt = 1;
        raiz = novo;
        novo->indice = lista.fim;
        return true;
    }
    if( raiz->info == dado ) return false;
    if( dado < raiz->info )
        flag = inserir(raiz->esq, dado, lista);
    else
        flag = inserir(raiz->dir, dado, lista);
    if( flag ){
        int aE = altura(raiz->esq);
        int aD = altura(raiz->dir);
        if( aE-aD == 2 || aE-aD == -2 ) raiz = rotacao_avl(raiz);
        raiz->alt = calcular_altura(raiz);
    }
    return flag;
}

template <typename T>
No <T> *buscar_valor_troca(No <T> *raiz){
    if( raiz->dir == NULL )
        return raiz;
    else
        return buscar_valor_troca(raiz->dir);
}

template <typename T>
bool retirar( No <T> *&raiz, T dado ){
    bool flag;

    if( raiz == NULL ) return false;
    if( raiz->info == dado ){
        No <T> *aux = raiz;
        if( raiz->esq == NULL && raiz->dir == NULL ){ // No folha
            raiz->indice = nullptr;
            raiz = NULL;
            delete aux;
            return true;
        }
        if( raiz->esq != NULL && raiz->dir == NULL ){ // Tem filho a esq
            raiz->indice = nullptr;
            raiz = raiz->esq;
            delete aux;
            return true;
        }
        if( raiz->esq == NULL && raiz->dir != NULL ){ // Tem filho a dir
            raiz->indice = nullptr;
            raiz = raiz->dir;
            delete aux;
            return true;
        }
        // tem 2 filhos
        raiz->indice = nullptr;
        No <T> *troca = buscar_valor_troca(raiz->esq);
        raiz->info = troca->info;
        return retirar(raiz->esq, troca->info);
    }
    if( dado < raiz->info )
        flag = retirar(raiz->esq, dado);
    else
        flag = retirar(raiz->dir, dado);
    if( flag ){
        int aE = altura(raiz->esq);
        int aD = altura(raiz->dir);
        if( aE-aD == 2 || aE-aD == -2 ) raiz = rotacao_avl(raiz);
        raiz->alt = calcular_altura(raiz);
    }
    return flag;
}

template <typename T>
bool pesquisar( No <T> *raiz, T dado ){
    if( raiz == NULL ) return false;
    if( raiz->info == dado ) return true;
    if( dado < raiz->info )
        return pesquisar(raiz->esq, dado);
    else
        return pesquisar(raiz->dir, dado);
}

template <typename T>
void prefixado( No <T> *raiz ){
    if( raiz == NULL ) return;
    cout << raiz->info << " (" << raiz->alt << ") ";
    prefixado(raiz->esq);
    prefixado(raiz->dir);
}

template <typename T>
void infixado( No <T> *raiz ){
    if( raiz == NULL ) return;
    infixado(raiz->esq);
    cout << raiz->info << " (" << raiz->alt << ") ";
    infixado(raiz->dir);
}

template <typename T>
void posfixado( No <T> *raiz ){
    if( raiz == NULL ) return;
    posfixado(raiz->esq);
    posfixado(raiz->dir);
    cout << raiz->info << " (" << raiz->alt << ") ";
}

template <typename T>
void liberar( No <T> *raiz ){
    if( raiz == NULL ) return;
    liberar(raiz->esq);
    liberar(raiz->dir);
    delete raiz;
}




