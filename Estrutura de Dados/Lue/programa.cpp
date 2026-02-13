//#define MAX_TAM 50
#include "lue.hpp"
#include <iostream>
using namespace std;

int main(){
    Lue <int> lista1;

    inicializar(lista1);
    inserir_final(lista1, -1);
    inserir_final(lista1, 10);
    inserir_final(lista1, 15);
    inserir_final(lista1, 20);
    inserir_final(lista1, 25);
    inserir_final(lista1, 30);
    inserir_final(lista1, 35);
    inserir_final(lista1, 40);
    inserir_final(lista1, 45);
    inserir_final(lista1, 50);

    cout << "Lista 1: ";
    mostrar(lista1);
    cout << endl;
    cout << "Lista 1: ";
    retirar(lista1, -1);
    retirar(lista1, 25);
    retirar(lista1, 50);
    mostrar(lista1);
    inserir(lista1, 99);
    inserir(lista1, -2);
    cout << endl;
    cout << "Lista 1: ";
    mostrar(lista1);

    cout << endl;
}
