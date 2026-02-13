#include "dominoLista.hpp"
#include "dominoLue.hpp"
#include <cstdlib>
#include <ctime>

struct Jogador{
    LUE::Lue maoJogador;
};

struct MaiorDupla{
    int jogador;
    LUE::Peca peca;
};

void embaralharPecas(LE::Lista &monte){
    srand(time(nullptr));
    for(int i = monte.ultimo; i > 0; i--){
        int j = rand() % (i+1);

        LE::Peca t = monte.pecas[i];
        monte.pecas[i] = monte.pecas[j];
        monte.pecas[j] = t;
    }
}

void criarPecas(LE::Lista &monte){ // Criar peças
    LE::inicializar(monte);
    for(int i = 0; i <= 6; i++){
        for(int j = i; j <= 6; j++){
            LE::inserirIF(monte, {i,j}, false);
        }
    }
    embaralharPecas(monte);
}

void maoUnica(LUE::Lue &maoJogador, LE::Lista &monte){
    LUE::inicializar(maoJogador);
    for(int j = 0; j < 7; j++){
        LUE::inserirIF(maoJogador, LUE::converter(monte.pecas[0]), false);
        LE::removerIF(monte, true);
    }
}

bool distribuirPecas(int numJogadores, LE::Lista &monte, Jogador jogadores[]){

    if(numJogadores <= 1 || numJogadores > 4) return false;

    for(int i = 0; i < numJogadores; i++){
        maoUnica(jogadores[i].maoJogador, monte);
    }

    return true;
}

void mostrarMaos(Jogador jogador){
    LUE::mostrar(jogador.maoJogador);
}

bool comprarPeca(LUE::Lue &maoJogador, LE::Lista &monte){ // Só adiciona a peca no fim do LUE
    if(LE::tamanho(monte) == 0) return false;
    LUE::Peca novaPeca = LUE::converter(monte.pecas[0]);
    LUE::inserirIF(maoJogador, novaPeca, false);
    LE::removerIF(monte, true);
    return true;
}

void mostrarCampo(LUE::Lue &campo){
    LUE::mostrar(campo);
}

LUE::Peca acharPecaIndice(LUE::Lue maoJogador, int pos){
    LUE::Peca pecaEscolhida = {-1,-1};
    if(pos >= LUE::tamanho(maoJogador) || pos < 0) return {-1,-1};
    
    LUE::No *aux = maoJogador.comeco;
    for(int i = 0; i < pos; i++)
        aux = aux->elo;

    return aux->peca;
}

MaiorDupla maiorPecaJogador(int numJogadores, Jogador jogadores[]){
    MaiorDupla maiorDupla;
    LUE::No *aux;
    LUE::Peca pecaMaior = {-1,-1};
    LUE::Peca pecaAtual;
    int jogadorMaior = 0;
    for(int i = 0; i < numJogadores; i++){
        LUE::No *aux = jogadores[i].maoJogador.comeco;
        while(aux != nullptr){
            if(aux->peca.ladoA == aux->peca.ladoB){
                pecaAtual = aux->peca;
                if(pecaAtual.ladoA >= pecaMaior.ladoA){
                    pecaMaior = pecaAtual;
                    jogadorMaior = i;
                }
            }
            aux = aux->elo;
        }
    }

    maiorDupla.peca = pecaMaior;
    maiorDupla.jogador = jogadorMaior;

    return maiorDupla;
}

void inicializarCampo(int numJogadores, Jogador jogadores[], LUE::Lue &campo){
    LUE::inicializar(campo);

    MaiorDupla maiorPecaEJogador = maiorPecaJogador(numJogadores, jogadores);

    int maiorJogador = maiorPecaEJogador.jogador;
    LUE::Peca pecaMaior = maiorPecaEJogador.peca;
    
    int maiorPos = LUE::indice(jogadores[maiorJogador].maoJogador, pecaMaior);

    LUE::inserirIF(campo, pecaMaior, true);
    LUE::removerPos(jogadores[maiorJogador].maoJogador, maiorPos);
}

LUE::Peca inversor(LUE::Peca &pecaEscolhida){
    LUE::Peca temp;
    temp.ladoA = pecaEscolhida.ladoA;
    pecaEscolhida.ladoA = pecaEscolhida.ladoB;
    pecaEscolhida.ladoB = temp.ladoA;
    return pecaEscolhida;
}

bool inserirPeca(LUE::Lue &maoJogador, LUE::Peca &pecaEscolhida, int pos, LUE::Lue &campo, bool inicio){ // Um boolean para repassar se quer no fim ou no início

    bool jogadaValida = false;
    if(LUE::tamanho(maoJogador) == 0) return false;

    if(inicio){
        if(pecaEscolhida.ladoB == campo.comeco->peca.ladoA){
            jogadaValida = true;
        } else if(pecaEscolhida.ladoA == campo.comeco->peca.ladoA){
            pecaEscolhida = inversor(pecaEscolhida);
            jogadaValida = true;
        }
        if(jogadaValida){
            LUE::inserirIF(campo, pecaEscolhida, true);
            LUE::removerPos(maoJogador, pos);
            return true;
        }
    } else {
        if(pecaEscolhida.ladoA == campo.fim->peca.ladoB){
            jogadaValida = true;
        } else if(pecaEscolhida.ladoB == campo.fim->peca.ladoB){
            pecaEscolhida = inversor(pecaEscolhida);
            jogadaValida = true;
        }
        if(jogadaValida){
            LUE::inserirIF(campo, pecaEscolhida, false);
            LUE::removerPos(maoJogador, pos);
            return true;
        }
    }
    return false;
}

int analisarCondicao(int numJogadores, int passagemVezesSeguidas, Jogador jogadores[], int jogadorDaVez){ // Toda rodada verificará se alguma das condições foram concluídas (Empate ou vitória)

    if(LUE::tamanho(jogadores[jogadorDaVez].maoJogador) == 0) return 1; // Condição 1
    if (passagemVezesSeguidas == numJogadores) return 2; // Condição 2

    return 0; // Continua
}