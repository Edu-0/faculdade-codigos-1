#include <iostream>
#include "avl2.hpp"
#include "lde.hpp"
using namespace std;

template<typename T>
void inserirInfos(No <T> *&raizA, No <T> *&raizB, LDE::Lde &lista){
    LDE::InfoUser valor;

    cout << "Insira o nome: " << endl;
    cin >> valor.nome;
    cout << "Insira o codigo: " << endl;
    cin >> valor.codigo;

    LDE::inserir(lista, valor);

    inserir(raizA, valor.nome, lista);
    inserir(raizB, valor.codigo, lista);
}

template<typename T>
LDE::No *procurar(No <T> *raiz, T dado){
    if( raiz == NULL ) return nullptr;
    if( raiz->info == dado ) return raiz->indice;
    if( dado < raiz->info )
        return procurar(raiz->esq, dado);
    else
        return procurar(raiz->dir, dado);
}

template<typename T>
void retirarInfos(No <T> *&raizA, No <T> *&raizB, LDE::Lde &lista){
    char opcao;
    cout << "Deseja remover por nome (1) ou por codigo (2)?" << endl;
    cin >> opcao;

    string nome;
    string codigo;
    LDE::InfoUser valor;

    LDE::No* noEncontrado = nullptr;

    switch (opcao){
    case '1':
        cout << "Insira o nome: " << endl;
        cin >> nome;

        noEncontrado = procurar(raizA, nome);
        if (noEncontrado == nullptr) {
            cout << "Nome nao encontrado!" << endl;
            return;
        }

        nome = noEncontrado->info.nome;
        codigo = noEncontrado->info.codigo;

        break;
    case '2':
        cout << "Insira o codigo: " << endl;
        cin >> codigo;

        noEncontrado = procurar(raizA, codigo);
        if (noEncontrado == nullptr) {
            cout << "Codigo nao encontrado!" << endl;
            return;
        }

        nome = noEncontrado->info.nome;
        codigo = noEncontrado->info.codigo;

        break;
    default:
        cout << "Opcao invalida!" << endl;
        break;
    }

    valor.codigo = codigo;
    valor.nome = "";

    LDE::retirar(lista, valor);
    retirar(raizA, nome);
    retirar(raizB, codigo);
}

template<typename T>
LDE::No* pesquisarInfo(No <T> *&raizA, No <T> *&raizB){
    char opcao;
    cout << "Deseja pesquisar por nome (1) ou por codigo (2)?" << endl;
    cin >> opcao;

    string nome;
    string codigo;

    switch (opcao){
    case '1':
        cout << "Insira o nome: " << endl;
        cin >> nome;
        return procurar(raizA, nome);
        break;
    case '2':
        cout << "Insira o codigo: " << endl;
        cin >> codigo;
        return procurar(raizB, codigo);
        break;
    default:
        cout << "Opcao invalida!" << endl;
        return nullptr;
        break;
    }
}

int main(){

    LDE::Lde lista;
    inicializar(lista);

    No <string> *raizA = NULL; // Guardará por nome
    No <string> *raizB = NULL; // Guardará por código

    int num;
    int chave;
    char op;

    do{
        cout << endl << "Menu: " << endl;
        cout << "\t1 - Inserir" << endl;
        cout << "\t2 - Retirar" << endl;
        cout << "\t3 - Pesquisar" << endl;
        cout << "\t4 - Caminhamento Infixado" << endl;
        cout << "\t0 - Fim" << endl;
        cout << "\t\tOpcao: ";
        cin >> op;
        cin.ignore();

        switch(op){
            case '0' : return 0;
            case '1' :
                inserirInfos(raizA, raizB, lista);
                break;
            case '2' :
                retirarInfos(raizA, raizB, lista);
                break;
            case '3' :{
                LDE::No* encontrado = pesquisarInfo(raizA, raizB);
                if (encontrado)
                    cout << "Encontrado: Nome: " << encontrado->info.nome << ", Codigo: " << encontrado->info.codigo << endl;
                else
                    cout << "Nao encontrado!" << endl;
                break;
            }
            case '4' :
                cout << endl << "Infixado (Por nome): ";
                infixado(raizA);

                cout << endl << "Infixado (Por codigo): ";
                infixado(raizB);

                cout << endl << "Mostrando lista: ";
                LDE::mostrarLista(lista);

                break;
            default :
                cout << endl << "Erro: opcao invalida";
        }

    }while( op != 0 );

    cout << endl;
}
