/*
    Trabalho de: Eduardo José de Souza
*/

#include <iostream>
#include "dominoRegras.hpp"
using namespace std;

bool jogarVez(int jogador, Jogador jogadores[], LUE::Lue &campo, LE::Lista &monte) {
    while (true) {
        int tamanhoMao = LUE::tamanho(jogadores[jogador].maoJogador);
        for (int i = 0; i < tamanhoMao; i++) {
            LUE::Peca peca = acharPecaIndice(jogadores[jogador].maoJogador, i); // Pega a peça na posição i da mão do jogador
            if (inserirPeca(jogadores[jogador].maoJogador, peca, i, campo, true)) { // Tenta inserir no início
                cout << "Jogador " << jogador+1 << " - " << " Peca inserida no inicio: [ " << peca.ladoA << " | " << peca.ladoB << " ]" << endl;
                return true;
            }
            if (inserirPeca(jogadores[jogador].maoJogador, peca, i, campo, false)) { // Tenta inserir no fim
                cout << "Jogador " << jogador+1 << " - " << " Peca inserida no final: [ " << peca.ladoA << " | " << peca.ladoB << " ]" << endl;
                return true;
            }
        }
        if (LE::tamanho(monte) > 0) { // Nenhuma peça válida. Tenta comprar
            cout << "\nJogador " << jogador + 1 << " tentou comprar uma peca.\n";
            if (comprarPeca(jogadores[jogador].maoJogador, monte)) { // Se conseguir comprar
                cout << "\nE comprou com exito a peca: [ " << jogadores[jogador].maoJogador.fim->peca.ladoA << " | " << jogadores[jogador].maoJogador.fim->peca.ladoB << " ]";
                cout << "\nTentando jogar novamente\n\n";
                continue; // Tenta jogar novamente
            }
        }

        // Monte vazio e peça inválida. Sobrará apenas passar a vez, no código
        return false;
    }
}


int main(){
    int numJogadores = 0;

    do{

        cout << "Selecione o numero de jogadores: ";
        cin >> numJogadores;

        if(numJogadores > 4 || numJogadores < 2){
            cout << "Numero de jogadores invalido, tente novamente!" << endl;
        }

    }while(numJogadores > 4 || numJogadores < 2);

    Jogador *jogadores = new Jogador[numJogadores];

    /*
        Preparando o Jogo
    */

    // 1. Inicializando monte
    LE::Lista monte;
    LE::inicializar(monte);

    // 2. Inicializando peças
    criarPecas(monte);
    LE::mostrar(monte);

    // 3. Distribuindo peças
    distribuirPecas(numJogadores, monte, jogadores);

    // 4. Exibe as mãos de cada jogador (para conferência)
    for(int i = 0; i < numJogadores; i++){
        cout << "\nMao do Jogador " << i+1 << ": ";
        mostrarMaos(jogadores[i]);
    }

    // Criando campo
    LUE::Lue campo;
    inicializarCampo(numJogadores, jogadores, campo);
    
    int jogadorDaVez = maiorPecaJogador(numJogadores, jogadores).jogador; // Jogador que começa
    int passadas = 0;
    int rodada = 1;
    bool fimJogo = false;

    cout << "\n### Inicio do Jogo ###\n";

    while(!fimJogo){
        // Tenta jogar
        cout << "\nRodada " << rodada << endl;
        bool jogou = jogarVez(jogadorDaVez, jogadores, campo, monte);

        // Se não foi possível inserir peça:
        if (!jogou) {
            cout << "\nJogador " << jogadorDaVez + 1 << " passou a vez.\n";
            passadas++;
        }else{
            passadas = 0;
        }

        // Verificação de fim. 2 condições: Mão do jogador vazia, vitória. todos os jogadores passaram, empate.
        int condicao = analisarCondicao(numJogadores, passadas, jogadores, jogadorDaVez);
        if(condicao == 1){
            cout << "\nJogador " << jogadorDaVez + 1 << " venceu!" << endl;
            fimJogo = true;
        }else if(condicao == 2){
            cout << "\nOs jogadores empataram!" << endl;
            fimJogo = true;
        }

        // Próxima rodada
        rodada++;
        // Próximo jogador
        jogadorDaVez = (jogadorDaVez + 1) % numJogadores;
    }

    cout << "\n### Fim de Jogo ###\n";

    cout << "\nRodadas: " << rodada << endl;

    cout << "\nCampo final: \n";
    mostrarCampo(campo);

    cout << "\nMonte final: ";
    LE::mostrar(monte);

    // Exibe as mãos finais dos jogadores
    cout << "\nMao final: " << endl;
    for(int i = 0; i < numJogadores; i++){
        cout << endl << "Mao jogador " << i+1 << ": ";
        mostrarMaos(jogadores[i]);
    }

    /*
        Liberando campo
    */

    LUE::liberar(campo);
    for(int i = 0; i < numJogadores; i++){
        LUE::liberar(jogadores[i].maoJogador);
    }
    delete [] jogadores;

    return 0;
}