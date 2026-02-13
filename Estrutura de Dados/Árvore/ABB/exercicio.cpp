#include <iostream>
#include "abb.hpp"
using namespace std;

int main(){
    No <string> *raiz;

    inicializar(raiz);

    inserir<string>(raiz, "Eduardo", 50);

    inserir<string>(raiz, "Teste", 30);
    inserir<string>(raiz, "Capri", 35);
    inserir<string>(raiz, "Azerbaijao", 80);
    inserir<string>(raiz, "Atividades ilegais", 20);
    inserir<string>(raiz, "Corrida de Carrinho de Mao", 5);

    cout << "Prefixado => ";
    prefixado(raiz);
    cout << endl;

    cout << "Infixado => ";
    infixado(raiz);
    cout << endl;

    cout << "Posfixado => ";
    posfixado(raiz);
    cout << endl;

    cout << "5 esta?" << endl;

    if (pesquisar<string>(raiz, 5)){
        cout << "True" << endl;
    }else{
        cout << "False" << endl;
    }

    cout << "80 esta?" << endl;

    (pesquisar(raiz, 80)) ? cout << "True" << endl : cout << "False" << endl;

    cout << "35 esta?" << endl;

    (pesquisar(raiz, 35)) ? cout << "True" << endl : cout << "False" << endl;

    cout << "95 esta?" << endl;

    (pesquisar(raiz, 95)) ? cout << "True" << endl : cout << "False" << endl;

    cout << "7 esta?" << endl;

    (pesquisar(raiz, 7)) ? cout << "True" << endl : cout << "False" << endl;

    cout << "AAAA esta?" << endl;

    (pesquisar<string>(raiz, "AAAA")) ? cout << "True" << endl : cout << "False" << endl;

    cout << "Eduardo esta?" << endl;

    (pesquisar<string>(raiz, "Eduardo")) ? cout << "True" << endl : cout << "False" << endl;

    cout << "Atividades ilegais esta?" << endl;

    (pesquisar<string>(raiz, "Atividades ilegais")) ? cout << "True" << endl : cout << "False" << endl;

    liberar(raiz);

}
