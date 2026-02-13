#include <iostream>
using namespace std;

template <typename T>
struct No{
    T info;
    int chave;
    No <T> *esq=NULL, *dir=NULL;
};

template <typename T>
void inicializar(No <T> *&raiz){
    raiz = nullptr;
}

template <typename T>
bool inserir(No <T> *&raiz, T valor, int chave){
    if(raiz == NULL){
        No<T> *novo = new No<T>;
        novo->info = valor;
        novo->chave = chave;
        raiz = novo;
        return true;
    }else{
        if(raiz->chave == chave) return false;
        if(raiz->chave > chave) // Esquerda
            return inserir(raiz->esq, valor, chave);
        else // Direita
            return inserir(raiz->dir, valor, chave);
    }
    return false;
}

template <typename T>
bool pesquisar(No <T> *raiz, int chave){
    if(raiz == nullptr)
        return false;
    if(raiz->chave == chave)
        return true;
    if(raiz->chave > chave)
        return pesquisar(raiz->esq, chave);
    else
        return pesquisar(raiz->dir, chave);
}

template <typename T>
bool pesquisar( No <T> *raiz, T dado){
    if(raiz == nullptr)
        return false;
    if(raiz->info == dado)
        return true;
    return pesquisar(raiz->esq, dado) || pesquisar(raiz->dir, dado);
}

template <typename T>
void prefixado( No <T> *raiz ){
    if(raiz == NULL) return;
    cout << raiz->info << " (" << raiz->chave << ") ";
    prefixado(raiz->esq);
    prefixado(raiz->dir);
}

template <typename T>
void infixado( No <T> *raiz ){
    if(raiz == NULL) return;
    infixado(raiz->esq);
    cout << raiz->info << " (" << raiz->chave << ") ";
    infixado(raiz->dir);
}

template <typename T>
void posfixado( No <T> *raiz ){
    if(raiz == NULL) return;
    posfixado(raiz->esq);
    posfixado(raiz->dir);
    cout << raiz->info << " (" << raiz->chave << ") ";
}

template <typename T>
void liberar( No <T> *raiz ){
    if(raiz == NULL) return;
    liberar(raiz->esq);
    liberar(raiz->dir);
    delete raiz;
}



