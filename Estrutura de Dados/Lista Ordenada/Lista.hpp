#ifndef MAX_TAM
#define MAX_TAM 100
#endif

template <typename T>
struct Lista{
    T vetor[MAX_TAM] = {};
    int ultimo, pos;
};

//
// OPERA��ES PRIMITIVAS
//

template <typename T>
void inicializar( Lista <T> &lista ){
    lista.ultimo = 0;
    lista.pos = 0;
}

template <typename T>
bool inserir_final(Lista <T> &lista, T valor){
    if (MAX_TAM <= lista.ultimo){
        return false;
    }
    
    lista.vetor[lista.ultimo++] = valor;

    return true;
}

// Inser��o em ordem crescente
template <typename T>
bool inserir(Lista <T> &lista, T valor){
    if (MAX_TAM <= lista.ultimo){
        return false;
    }
    lista.pos = 0;
    T proximo;
    for(int i = 0; i <= lista.ultimo; i++){
        proximo = lista.vetor[i];
        if(valor > proximo){ // Se o valor é maior que o próximo, avança a posição (lista.pos++).
            avancar(lista);
        }else if (valor < proximo){ // Se valor menor que próximo, entra antes do valor seguinte.
            for(int j = lista.ultimo; j > lista.pos; j--){
                lista.vetor[j] = lista.vetor[j-1]; // Começa, de trás para frente, levar os números para a próxima casa.
            }
            lista.vetor[lista.pos] = valor; // Insere o valor na casa agora livre.
            lista.ultimo++; // Aumenta o espaço da lista.
            return true;
        }
    }
    inserir_final(lista, valor); // No final, caso tenha sido maior que todos os próximos, sai do loop e coloca o número no final.
    // Não posso colocar em um else pq o fato do avancar() ter um retorno, leva para a próxima iteração e nunca é alcançado.

    return true;
    // Exemplo: 7, 4, 81, 26, 1 -> 1, 4, 7, 26, 81
}

template <typename T>
bool retirar(Lista <T> &lista, T valor){
    lista.pos = 0;
    for(int i = 0; i <= lista.ultimo; i++){
        avancar(lista);
        if(lista.vetor[i] == valor){
            for(int j = lista.pos-1; j <= lista.ultimo; j++){
                lista.vetor[j] = lista.vetor[j+1];
            }
            lista.ultimo--;
            return true;
        }
    }
    return false;
}

template <typename T>
void inicio(Lista <T> &lista){
    lista.pos = 0;
}

template <typename T>
void fim(Lista <T> &lista){
    lista.pos = lista.ultimo;
}

template <typename T>
bool avancar(Lista <T> &lista){
    if(lista.pos >= lista.ultimo - 1) return false; // -1 para eliminar a última casa adicionada pelo inserir final
    lista.pos++;
    return true;
}

template <typename T>
bool voltar(Lista <T> &lista){
    if(lista.pos <= 0) return false;
    lista.pos--;
    return true;
}

template <typename T>
T buscar(Lista <T> &lista){
    return lista.vetor[lista.pos];
}