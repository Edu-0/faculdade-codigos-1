#define MAX_TAM 100
#include "Lista.hpp"
#include <iostream>

using namespace std;

template <typename T>
void mostrar(Lista <T> &lista){
    inicio(lista);
    do{
        cout << buscar(lista) << endl;
    }while(avancar(lista));
}

/* template <typename T>
void mostrar(Lista <T> &lista){
    for(int i = 0; i <= lista.ultimo; i++){
        cout << lista.vetor[i] << endl;
    }
} */

int main(){
    Lista <int> l1;

    inicializar(l1);
    
    inserir(l1, 7);
    inserir(l1, 4);
    inserir(l1, 81);
    inserir(l1, 26);
    inserir(l1, 1);
    inserir(l1, 35);
    inserir(l1, 19);
    inserir(l1, 2);
    inserir_final(l1, 1);
    retirar(l1, 81);

    mostrar(l1);

    /* mostrar(l1); */

    /* inicio(l1);
    cout << buscar(l1) << endl;
    voltar(l1);
    cout << buscar(l1) << endl; */

}
