#include <iostream>
#include "arvores.hpp"
using namespace std;

int main(){
    No <char> *raiz = arvore01<char>();

    cout << "Prefixado => ";
    prefixado(raiz);
    cout << endl;

    cout << "Infixado => ";
    infixado(raiz);
    cout << endl;

    cout << "Posfixado => ";
    posfixado(raiz);
    cout << endl;

    liberar(raiz);

}
