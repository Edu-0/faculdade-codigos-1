/*
    Eduardo José de Souza
*/

#include <iostream>
#include <string>
using namespace std;

#define TAM 256

struct No{
    char ch;
    int freq;
    No *esq, *dir = NULL; // Usado para a árvore (0 esq, 1 dir)
    No *ant, *prox = NULL; // Usado para a LDE
};

struct Lista{
    No *comeco = NULL;
    No *fim = NULL;
};

struct Tabela{ // Guardará o caractere e a sequência de bits para chegar até ele.
    char ch;
    string bits; // Vou concatenando 0 e 1 pela chamada recursiva.
};

bool inserirOrdenado(Lista &lista, char ch, int fr){ // Usado para montar a lista inicial
    No *novo = new No{ch, fr, nullptr, nullptr, nullptr, nullptr};

    // Lista vazia
    if(lista.comeco == nullptr){
        lista.comeco = lista.fim = novo;
        return true;
    }

    // Inicio
    if(fr < lista.comeco->freq){
        novo->prox = lista.comeco;
        lista.comeco->ant = novo;
        lista.comeco = novo;
        return true;
    }

    // Fim
    if(fr >= lista.fim->freq){
        lista.fim->prox = novo;
        novo->ant = lista.fim;
        lista.fim = novo;
        return true;
    }

    // Meio
    No *ant = lista.comeco;
    No *prox = ant->prox;
    while (prox != nullptr) {
        if (ant->freq <= fr && fr < prox->freq) {
            ant->prox = novo;
            novo->ant = ant;
            novo->prox = prox;
            prox->ant = novo;
            return true;
        }
        ant  = prox;
        prox = prox->prox;
    }

    return false;
}

bool inserirOrdenado(Lista &lista, No *no){ // Sobrecarga da função anterior (Usado para montar a árvore)
    // Lista vazia
    if(lista.comeco == nullptr){
        lista.comeco = lista.fim = no;
        return true;
    }

    // Inicio
    if(no->freq < lista.comeco->freq){
        no->prox = lista.comeco;
        lista.comeco->ant = no;
        lista.comeco = no;
        return true;
    }

    // Fim
    if(no->freq >= lista.fim->freq){
        lista.fim->prox = no;
        no->ant = lista.fim;
        lista.fim = no;
        return true;
    }

    // Meio
    No *ant = lista.comeco;
    No *prox = ant->prox;
    while (prox != nullptr) {
        if (ant->freq <= no->freq && no->freq < prox->freq) {
            ant->prox = no;
            no->ant = ant;
            no->prox = prox;
            prox->ant = no;
            return true;
        }
        ant  = prox;
        prox = prox->prox;
    }
    return false;
}

No* retirarInicio(Lista &lista){
    if (lista.comeco == nullptr) return nullptr; // Se está vazia
    No* aux = lista.comeco;
    lista.comeco = lista.comeco->prox; // Mudo o novo começo

    if(lista.comeco != nullptr) lista.comeco->ant = nullptr; // Se não ficou vazia, mudo o pont. ant. para null
    else lista.fim = nullptr; // Se não, ela está vazia

    aux->prox = aux->ant = nullptr;

    return aux;
}

Lista gerarListaFrequencia(string frase){
    int tabela[TAM] = {};
    Lista lista;

    for(int i = 0; i < frase.length(); i++){ // Contador que irá incrementar a frequência de cada caractere
        tabela[frase[i]]++;
    }

    for(int i = 0; i < TAM; i++){ // Percorro a tabela de frequências
        // Se a frequência for diferente de 0, insiro na lista
        if(tabela[i] != 0){
            inserirOrdenado(lista, (char)i, tabela[i]);
        }
    }

    return lista;
}

No* criarArvore(string frase){
    Lista lista = gerarListaFrequencia(frase);
    while(lista.comeco != nullptr && lista.comeco->prox != nullptr){ // Enquanto houver mais de um nó na lista
        No *n1 = retirarInicio(lista); // Retiro os dois primeiros nós da lista
        No *n2 = retirarInicio(lista);

        No *pai = new No{'*', n1->freq + n2->freq, n1, n2, nullptr, nullptr}; // Passo nullptr para ant e prox porque não estão mais em uma LDE, somo as frequências dos nós retirados e crio um novo nó pai 
        inserirOrdenado(lista, pai);
    }
    return lista.comeco;
}

int numeroFolhas(No *raiz){
    if(raiz == nullptr) return 0;

    if(raiz->ch == '*'){
        return numeroFolhas(raiz->esq) + numeroFolhas(raiz->dir); // Aqui está ignorando (não pensei em forma melhor)
    }
    if(raiz->esq == nullptr && raiz->dir == nullptr){
        return 1; // Irá somar 1
    }
    return numeroFolhas(raiz->esq) + numeroFolhas(raiz->dir);
}

void gerarTabela(No *raiz, Tabela tabela[], string seq, int &cont){
    if(raiz->esq == nullptr && raiz->dir == nullptr){ // Se for uma folha, adiciona na tabela
        tabela[cont].ch = raiz->ch;
        if(seq.empty()){ // Essencial para se tiver apenas 1 caractere (será folha e raiz), já que não terá caminhamento e cairá aqui primeiro
            tabela[cont].bits = "0";
        }else{ // Caso haja caminhamento
            tabela[cont].bits = seq;
        }
        cont++;
        return;
    }
    gerarTabela(raiz->esq, tabela, seq+"0",cont);
    gerarTabela(raiz->dir, tabela, seq+"1",cont);
}

Tabela* criarTabela(No *raiz){ // Aqui estou inicializando a tabela de bits com o que será necessário
    Tabela *tabelaBits = new Tabela[numeroFolhas(raiz)];
    string seq = "";
    int cont = 0;
    gerarTabela(raiz, tabelaBits, seq, cont);
    return tabelaBits;
}

void imprimirTabela(Tabela tabelaBits[], int tam){
    for(int i = 0; i < tam; i++){
        cout << "\t" << tabelaBits[i].ch << " -> " << tabelaBits[i].bits << endl;
    }
}

string procurarTabela(Tabela tabela[], int tam, char ch){
    for(int i = 0; i < tam; i++){
        if(tabela[i].ch == ch){
            return tabela[i].bits;
        }
    }
    return "";
}

string comprimir(Tabela tabela[], string frase, int tam){
    /*
    Pego a frase -> Pego a letra -> Procuro na tabela a seq. de bits correspondente (no procurarTabela()) -> Adiciono no string fraseComprimida
    */
    string fraseComprimida = "";

    for(int i = 0; i < frase.length(); i++){
        fraseComprimida += procurarTabela(tabela, tam, frase[i]);
    }

    return fraseComprimida;
}

void descomprimir(No *raizI, No *raiz, string fraseC, int &cont, string &fraseD){
    
    if(raizI->esq == nullptr && raizI->dir == nullptr){ // Caso tenha apenas um caractere
        for(int i = 0; i < fraseC.length(); i++){ // Percorro a string comprimida e adiciono o caractere na fraseD
            fraseD += raizI->ch;
        }
        return; // Retorna para caso haja apenas 1 caractere/folha
    }
    
    if(raiz->esq == nullptr && raiz->dir == nullptr){ // Se for uma folha, adiciona o caractere encontrado na fraseD
        fraseD += raiz->ch;
        descomprimir(raizI, raizI, fraseC, cont, fraseD); // Volto para a raiz para continuar a descompressão, para o próximo caractere
        return;
    }
    cont++; // Mantem a posição do bit atual na string comprimida
    if (cont >= fraseC.length()) return; // Se já percorreu toda a string comprimida, não faz nada
    if(fraseC[cont] == '0')descomprimir(raizI, raiz->esq, fraseC, cont, fraseD); // Se 0 -> Esquerda
    else if(fraseC[cont] == '1')descomprimir(raizI, raiz->dir, fraseC, cont, fraseD); // Se 1 -> Direita
}

void descomprimir(No *raiz, string fraseC, string &fraseD){ // Wrapper para a função descomprimir, passando a raiz inicial
    int cont = -1;
    descomprimir(raiz, raiz, fraseC, cont, fraseD);
}

void liberarArvore(No *raiz){ // Liberar da memória a árvore
    if(raiz == nullptr) return;
    liberarArvore(raiz->esq);
    liberarArvore(raiz->dir);
    delete raiz;
}

void inicializar(){
    /*
        Inicialização da raiz:
    */
   
    string frase;
    cout << "Digite a frase para rodar: ";
    getline(cin, frase);
    cout << endl;

    if(frase.empty()){
        cout << "Nada foi inserido, encerrando programa!" << endl;
        return;
    }

    cout << "-> Frase: " << frase << endl;
    cout << endl;

    No *raiz = criarArvore(frase);

    /*
        Criação da Tabela:
    */

    Tabela *tabelaBits = criarTabela(raiz);
    int tam = numeroFolhas(raiz);
    cout << "-> Tabela de Bits: " << endl;
    cout << "     Char -> Bits" << endl;
    imprimirTabela(tabelaBits, tam);

    /*
        Compressão da frase:
    */

    string fraseComprimida = comprimir(tabelaBits, frase, tam);
    cout << endl << "-> Frase comprimida: \n" << fraseComprimida << endl;

    /*
        Descompressão da Frase:
    */

    string textoOriginal = "";
    descomprimir(raiz, fraseComprimida, textoOriginal);
    cout << "-> Texto descomprimido: \n" << textoOriginal << endl;

    delete[] tabelaBits;
    liberarArvore(raiz);
}