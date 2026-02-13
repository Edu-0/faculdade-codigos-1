#include <iostream>
using namespace std;

// Modelo do NO
template <typename T>
struct No{
    // informa��o
    T info;
    // apontadores
    No <T> *elo;
};

// Lista Unicamente Encadeada
template <typename T>
struct Lue{
    No <T> *comeco;
    No <T> *fim;
};

//
// OPERAÇÕES PRIMITIVAS
//

template <typename T>
void inicializar(Lue <T> &lista){
    lista.comeco = NULL;
    lista.fim = NULL;
}

template <typename T>
bool inserir_final(Lue <T> &lista, T valor){

    No<T> *novo = new No<T>();

    if(novo == NULL) return false; // Caso a memória esteja cheia.

    novo->info = valor; // No novo item eu insiro o valor
    novo->elo = NULL; // No novo item eu coloco o endereço do próximo como NULL, pois n sei qual é

    if(lista.comeco == NULL){ // Caso não tenha começo, isso é, vazia
        lista.comeco = novo; // Coloco o endereço do elemento como começo
        lista.fim = novo; // Coloco o endereço do elemento como último
    } else {
        lista.fim->elo = novo; // Coloco no último valor guardado anteriormente, o endereço do novo item. Isso é, antes quando "novo->elo = NULL", agora guarda o endereço de "novo"
        lista.fim = novo; // Coloco o endereço do novo item em último
    }

    return true;
}

// Ordem crescente
template <typename T>
bool inserir(Lue <T> &lista, T valor){

    No<T> *novo = new No<T>();

    if(novo == NULL) return false;

    novo->info = valor;
    novo->elo = NULL; // Vai variar em um dos 4 casos.

    if(lista.comeco == NULL){ // Se a lista estiver vazia
        lista.comeco = novo;
        lista.fim = novo;
        return true;
    }

    No<T> *atual = lista.comeco; // Inicia no começo
    No<T> *anterior = nullptr; // Inicia zerado

    while(atual != nullptr){ // Verifica até o último.

        if (novo->info < lista.comeco->info) { // Se o valor for menor que o primeiro item faça:
            novo->elo = lista.comeco; // O elo do novo recebe o endereço do elo guardado no começo
            lista.comeco = novo; // O item novo vira o novo começo
            return true;
        } else if (novo->info < atual->info) { // Se o valor do item for maior que o valor do item atual faça:
            anterior->elo = novo; // O elo do anterior recebe o novo
            novo->elo = atual; // O elo do novo recebe o endereço do atual, que foi maior que ele
            return true;
        }
        anterior = atual; // Guarda o valor que já passou e sei que é menor que o valor.
        atual = atual->elo;
    }

    lista.fim->elo = novo; // Se o valor for o último da lista. Isso é, maior que todos.
    lista.fim = novo;
    return true;
}

template <typename T>
bool retirar(Lue <T> &lista, T valor){
    No<T> *atual = lista.comeco;
    No<T> *anterior = nullptr;

    while(atual != nullptr){ // Verifica até o final da lista
        if(atual->info == valor){ // Se a informação do atual é a mesma do valor
            if(anterior == nullptr){ // Se for o primeiro
                lista.comeco = atual->elo; // Coloco o elo do próximo do atual no começo
                if(lista.comeco == nullptr){ // Se a lista ficou vazia
                    lista.fim = nullptr;
                }
            }else if(atual->elo == nullptr){ // Se for o ultimo
                lista.fim = anterior; // Apenas atualizo qual o último elemento da lista, depois deleto o atual
                anterior->elo = NULL; // Tirando a ligação com o nó anterior
            }else{ // Se for o do meio
                anterior->elo = atual->elo; // Coloco o elo do próximo no anterior, deletando o do meio (atual)
            }
            delete atual; // Deleto o nó
            return true; // Encerro
        }
        anterior = atual;
        atual = atual->elo; // Atual vai ser o valor a ser deletado
    }
    return false;
}

template <typename T>
T pesquisar(Lue <T> &lista, T valor){
    No<T> *aux = lista.comeco;
    while(aux != NULL){
        if(aux->info == valor){
            return valor;
        }
        aux = aux->elo;
    }
    return -1; // Não achou
}

template <typename T>
void mostrar(Lue <T> lista){
    No<T> *aux = lista.comeco;
    while(aux != NULL){
        cout << aux->info << " ";
        aux = aux->elo;
    }
}