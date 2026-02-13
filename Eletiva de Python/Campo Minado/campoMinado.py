import numpy as np

def dificuldade(opcao):
    if(opcao == "1"):
        nome_arquivo = "facil.txt"
    if(opcao == "2"):
        nome_arquivo = "medio.txt"
    if(opcao == "3"):
        nome_arquivo = "dificil.txt"

    return nome_arquivo

def imprimirCampo(campo):
    x, y = campo.shape
    for i in range(x):
        for j in range(y):
            print(f"{int(campo[i, j]):3}", end=" ")
        print()

def tamanhoCampo(opcao):
    nome_arquivo = dificuldade(opcao)
    arquivo = open(nome_arquivo, "r")
    tam = arquivo.readline().rstrip("\n").split()
    x = int(tam[0])
    y = int(tam[1])

    arquivo.close()

    return x, y

def bombas(campo):
    qtdBombas = 0
    campo[campo == 1] = -1

    qtdBombas = np.sum(campo == -1)

    return campo, qtdBombas

def criarCampo(opcao):

    nome_arquivo = dificuldade(opcao)
    x, y = tamanhoCampo(opcao)

    arquivo = open(nome_arquivo, "r")

    campo_base = np.zeros((x,y)) # Colocando uma tupla, por isso do (())

    arquivo.readline() # Ignora a primeira linha

    for i in range(x):
        linha = arquivo.readline().strip()
        for j in range(y):
            campo_base[i,j] = int(linha[j])

    campo_base, qtdBombas = bombas(campo_base)

    arquivo.close()

    return campo_base, qtdBombas

def adjacencias(opcao):
    campo, qtdBombas = criarCampo(opcao) # Trazendo o campo com a dificuldade correta para cá.
    x, y = tamanhoCampo(opcao)

    for i in range(x):
        for j in range(y):
            if campo[i, j] == -1:
                pos_bx = i # Pegando a posição x da bomba
                pos_by = j # Pegando a posição y da bomba

                for k in range(-1, 2): # Vai de -1 até 1 da posição onde a bomba está
                    for l in range(-1, 2):
                        bx = pos_bx + k 
                        by = pos_by + l

                        if(bx >= 0 and bx < x and by >= 0 and by < y and campo[bx,by] != -1):
                            campo[bx,by]+=1
    return campo, qtdBombas

def campoBase(opcao):
    campo, qtdBombas = adjacencias(opcao) # Trazendo o campo com as adjacências corretas para cá, baseadas no campo base.
    return campo, qtdBombas

def criarCampoJogador(x, y):
    return np.zeros((x,y))

def aberturaVazios(campo, campo_base, x, y):
    contador = 0
    if campo[x,y] != 0:
        return 0
    
    campo[x,y] = -2

    for i in range(-1, 2):
        for j in range(-1, 2):
            bx, by = x + i, y + j

            if (bx >= 0 and bx < campo.shape[0] and by >= 0 and by < campo.shape[1]):
                if campo[bx,by] == 0:
                    if campo_base[bx,by] > 0:
                        campo[bx,by] = campo_base[bx,by]
                        contador += 1
                    elif campo[bx,by] == 0:
                        campo[bx,by] = -2
                        contador += 1
    return contador

def imprimirCampoJogador(campo):

    vazio = "-"
    nao_revelado = "#"

    for i in range(campo.shape[0]): # O campo.shape[0] está pegando a dimensão 0, que é a linha do array.
        for j in range(campo.shape[1]): # Assim como campo.shape[1] está pegando as colunas
            if campo[i,j] == 0:
                print(f"{nao_revelado}   ", end="")
            elif campo[i,j] == -2:
                print(f"{vazio}   ", end="")
            else:
                print(f"{int(campo[i,j])}   ", end="")
        print()

def jogo():
    tam_x, tam_y = tamanhoCampo(opcao)
    campo_jogador = criarCampoJogador(tam_x, tam_y)
    campo_base, qtdBombas = campoBase(opcao)
    
    jogadas = 0

    while (jogadas != campo_base.size - qtdBombas):
        imprimirCampoJogador(campo_jogador)
        while True:
            y = int(input("Digite a posição x: "))
            x = int(input("Digite a posição y: "))
            if(0 <= x < tam_x and 0 <= y < tam_y):
                if(campo_jogador[x,y] != 0):
                    print("Posição já jogada, tente novamente!")
                else:
                    break
            else:
                print("Input inválido, tente novamente!")
            
        if campo_base[x,y] == -1:
            print("Você perdeu!")
            imprimirCampo(campo_base)
            return
        else:
            jogadas += 1
            campo_jogador[x,y] = campo_base[x,y]
            jogadas += aberturaVazios(campo_jogador, campo_base, x, y)
            print(jogadas)
            


    imprimirCampo(campo_base)
    print("Você ganhou!")

# Início do código principal:
opcao = ""
while(opcao != "4"):

    opcao = ""

    print("1 - Fácil")
    print("2 - Médio")
    print("3 - Difícil")
    print("4 - Sair")
    opcao = input("Selecione a opcao: ").strip()

    if (opcao == "1"):
        jogo()

    if (opcao == "2"):
        jogo()

    if (opcao == "3"):
        jogo()

    if (opcao == "4"):
        break