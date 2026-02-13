#define MAX_TAM 28
#include <iostream>

/*
Sessão Lista Estática
*/

namespace LE{
    struct Peca{
        int ladoA;
        int ladoB;
    };

    struct Lista{
        Peca pecas[MAX_TAM];
        int ultimo, pos;
    };

    void inicializar(Lista &lista){
        lista.ultimo = -1;
        lista.pos = -1;
    }

    bool inserirIF(Lista &lista, Peca peca, bool inicio){
        if(lista.ultimo == MAX_TAM-1) return false;

        if(inicio){
            for(int i = lista.ultimo; i >= 0; i--){
                lista.pecas[i+1] = lista.pecas[i];
            }
            lista.pecas[0] = peca;
        }else{
            lista.pecas[lista.ultimo+1] = peca;
        }
        lista.ultimo++;
        return true;
    }

    bool inserirPos(Lista &lista, Peca peca, int pos){
        if(lista.ultimo == MAX_TAM-1) return false;
        if(pos < 0 || pos > lista.ultimo + 1) return false;

        if(pos == 0) return inserirIF(lista, peca, true);
        if(pos == lista.ultimo + 1) return inserirIF(lista, peca, false);

        for(int i = lista.ultimo; i >= pos; i--){
            lista.pecas[i+1] = lista.pecas[i];
        }

        lista.pecas[pos] = peca;
        lista.ultimo++;
        return true;
    }

    bool removerIF(Lista &lista, bool inicio){
        if(lista.ultimo == -1) return false;
        
        if(inicio){
            for(int i = 0; i < lista.ultimo; i++){
                lista.pecas[i] = lista.pecas[i+1];
            }
        } // Se não for no início, remove do fim (não precisa mover elementos)

        lista.ultimo--;
        return true;
    }

    bool removerPos(Lista &lista, int pos){
        if(lista.ultimo == -1) return false;
        if(pos < 0 || pos > lista.ultimo) return false;

        if(pos == 0) return removerIF(lista, true);
        if(pos == lista.ultimo) return removerIF(lista, false);

        for(int i = pos; i < lista.ultimo; i++){
            lista.pecas[i] = lista.pecas[i+1];
        }

        lista.ultimo--;
        return true;
    }

    int pesquisar(Lista &lista, Peca peca){
        for(int i = 0; i <= lista.ultimo; i++)
            if(lista.pecas[i].ladoA == peca.ladoA && lista.pecas[i].ladoB == peca.ladoB) return i;
        return -1;
    }

    void inicio(Lista &lista){
        lista.pos = 0;
    }

    void fim(Lista &lista){
        lista.pos = lista.ultimo;
    }

    void avancar(Lista &lista){
        lista.pos++;
    }

    void voltar(Lista &lista){
        lista.pos--;
    }

    Peca buscar(Lista &lista){
        return lista.pecas[lista.pos];
    }

    bool posicao_valida(Lista &lista){
        return (lista.pos >= 0 && lista.pos <= lista.ultimo);
    }

    void mostrar(Lista lista){
        for(int i = 0; i <= lista.ultimo; i++)
            std::cout << "[ "<< lista.pecas[i].ladoA << " | " << lista.pecas[i].ladoB << " ] ";
    }

    int tamanho(Lista lista){
        return lista.ultimo + 1;
    }
}