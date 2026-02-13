#include <iostream>

/*
Sessão Lista Unicamente Encadeada (LUE)
*/

namespace LUE{

    struct Peca{
        int ladoA;
        int ladoB;
    };

    struct No{
        Peca peca;
        No *elo;
    };

    struct Lue{
        No *comeco;
        No *fim;
    };

    int tamanho(Lue lista);

    void inicializar(Lue &lista){
        lista.comeco = NULL;
        lista.fim = NULL;
    }

    bool inserirIF(Lue &lista, Peca pecaNova, bool inicio){
        No *novo = new No;
        if(!novo) return false; // N conseguiu reservar memória para novo.
        novo->peca = pecaNova;
        novo->elo = NULL;

        if(lista.comeco == NULL){
            lista.comeco = lista.fim = novo;
        }else if(inicio){ // Inserção no início:
            novo->elo = lista.comeco;
            lista.comeco = novo;
        } else { // Inserção no fim
            lista.fim->elo = novo;
            lista.fim = novo;
        }
        return true;
    }

    bool inserirPos(Lue &lista, Peca pecaNova, int pos){
        int tamanhoLista = LUE::tamanho(lista);
        if(pos < 0 || pos > tamanhoLista) return false;
        No *novo = new No;
        if(!novo) return false;
        novo->peca = pecaNova;
        novo->elo = NULL;

        No *aux = lista.comeco;
        No *ant = nullptr;

        if(pos == 0) return inserirIF(lista, pecaNova, true);
        if(pos == tamanhoLista) return inserirIF(lista, pecaNova, false);

        for(int i = 0; i < pos; i++){
            ant = aux;
            aux = aux->elo;
        }

        ant->elo = novo; // Conecta o anterior ao novo
        novo->elo = aux; // Conecta o novo ao próximo (que foi o último elo registrado)
        return true;
    }

    bool removerIF(Lue &lista, bool inicio){

        if (lista.comeco == NULL) return false;

        No *aux = lista.comeco;
        No *ant = nullptr;

        if(inicio){ // Se for no início
            lista.comeco = aux->elo; // Coloco o ponteiro do começo no próximo (Se é o único item, lista.comeco == nullptr)
            if(lista.comeco == NULL) lista.fim = NULL; // Se o próximo elo for null, o fim tbm será.
        }else{ // Fim
            if(lista.comeco == lista.fim){ // Se só tiver um elemento (Fim sendo igual a início)
                lista.comeco = lista.fim = NULL;
            }else{
                while(aux != lista.fim){
                    ant = aux;
                    aux = aux->elo;
                }
                lista.fim = ant;
                ant->elo = NULL;
            }
        }
        delete aux;
        return true;
    }

    bool removerPos(Lue &lista, int pos){

        if (lista.comeco == NULL) return false;

        int tamanhoLista = LUE::tamanho(lista);
        if(pos < 0 || pos >= tamanhoLista) return false;
        No *aux = lista.comeco;
        No *ant = nullptr;

        if(pos == 0) return removerIF(lista, true); // No início
        if(pos == tamanhoLista - 1) return removerIF(lista, false); // No fim

        for(int i = 0; i < pos; i++){
            ant = aux;
            aux = aux->elo;
        }
        // No meio
        ant->elo = aux->elo;

        delete aux;
        return true;
    }

    Peca retornar(Lue &lista, Peca peca){ // Retorno o valor que estou procurando
        Peca pecaInvalida = {-1, -1};
        No *aux = lista.comeco;
        while(aux != NULL){
            if(peca.ladoA == aux->peca.ladoA && peca.ladoB == aux->peca.ladoB){
                return aux->peca;
            }
            aux = aux->elo;
        }
        return pecaInvalida; // Não achou
    }

    bool pesquisar(Lue &lista, Peca peca){
        No *aux = lista.comeco;
        while(aux != NULL){
            if(peca.ladoA == aux->peca.ladoA && peca.ladoB == aux->peca.ladoB) return true; // Achou
            aux = aux->elo;
        }
        return false; // Não achou
    }

    int indice(Lue lista, Peca peca){
        int i = 0;
        No *aux = lista.comeco;
        while(aux != NULL){
            if((peca.ladoA == aux->peca.ladoA && peca.ladoB == aux->peca.ladoB) || (aux->peca.ladoA == peca.ladoB && aux->peca.ladoB == peca.ladoA)) return i;
            i++;
            aux = aux->elo;
        }
        return -1;
    }

    void mostrar(Lue lista){
        No *aux = lista.comeco;
        while(aux != NULL){
            std::cout << "[ "<< aux->peca.ladoA << " | " << aux->peca.ladoB << " ] ";
            aux = aux->elo;
        }
    }

    int tamanho(Lue lista){
        int i = 0;
        No *aux = lista.comeco;
        while(aux != NULL){
            i++;
            aux = aux->elo;
        }
        return i;
    }

    LUE::Peca converter(LE::Peca peca){

        LUE::Peca pecaConvertida;

        pecaConvertida.ladoA = peca.ladoA;
        pecaConvertida.ladoB = peca.ladoB;

        return pecaConvertida;
    }

    void liberar(Lue &lista){
        No *prox, *aux = lista.comeco;
        while( aux != NULL ){
            prox = aux->elo;
            delete aux;
            aux = prox;
        }
    }
}