import cv2 as cv
import numpy as np

def bitfield(n):
    return [int(digit) for digit in bin(n)[2:]]

def gerar_mensagem(mensagem):
    lista = []
    for m in mensagem:
        val = ord(m)
        bits = bitfield(val)

        if len(bits) < 8:
            for a in range(8-len(bits)):
                bits.insert(0,0)
        lista.append(bits)
    arr = np.array(lista)
    arr = arr.flatten()
    return arr

def converter_mensagem(saida):
    bits = np.array(saida)
    mensagem_out = ''
    bits = bits.reshape((int(len(saida)/8), 8))
    for b in bits:
        sum = 0
        for i in range(8):
            sum += b[i]*(2**(7-i))
        mensagem_out += chr(sum)
    return mensagem_out

def converterImgBits(img, bitsArray):
    for i in range(img.shape[0]):
        for j in range(img.shape[1]):
            bitsArray.append(img[i, j, 2] % 2)
    return bitsArray

def esconderImg(arrayTexto, img):
    b = 0 # Contador para alterar apenas o desejado
    for i in range(img.shape[0]):
        for j in range(img.shape[1]):
            if b < len(arrayTexto):
                if arrayTexto[b] == 1: # Se eu o bit for 1, quero que ele seja impar (ou mantendo, ou indo de 0 para 1)
                    if img[i,j,2] % 2 == 0:
                        img[i, j, 2] += 1
                else: # Se o bit do texto for 0, quero que ou ele diminua para 0, ou mantenha 0
                    if img[i,j,2] % 2 == 1:
                        img[i, j, 2] -= 1
                b += 1
            else: # Após todos os bits do arrayTexto serem lidos e alterados na imagem, dou break
                break
    return img

#texto = "As vozes da cabeça de um viajante das galáxias fazem bem para o cérebro de um marinheiro de plumas aquáticas"

texto = input("Digite a mensagem que deseja criptografar: ")
separador = " ;;;;;" # Separador para saber onde a mensagem termina. 5 ; foram escolhidos pela baixa probabilidade de serem usados
texto += separador
arrayTexto = gerar_mensagem(texto)
img = cv.imread("Imagem.png")
imgCopia = img.copy() # Criando uma cópia da original para não alterá-la diretamente
bitsArray = []

if len(texto) <= img.shape[0] * img.shape[1]:

    imgCopia = esconderImg(arrayTexto, imgCopia)

    bitsArray = converterImgBits(imgCopia, bitsArray)

    bitsArray = np.array(bitsArray)

    print("Array de Texto a ser escondido:", arrayTexto)
    print("Array de Bits da imagem:", bitsArray)
    
    if (len(bitsArray) % 8) != 0: # Se o tamanho não for múltiplo de 8, adiciono 0 no final até ser (Uma gambiarra, mas que afeta nada)
        extra = 8 - (len(bitsArray) % 8)
        for i in range(extra):
            bitsArray = np.append(bitsArray, 0) # Isso serve para que pare de dar erro na hora de converter (Para se adaptar ao converter_mensagem)
    
    textoTraduzido = converter_mensagem(bitsArray)
    textoTratado = textoTraduzido.split(separador) # Separo em uma lista de strings, que será separada pelo separador e o primeiro elemento é o texto desejado

    print(textoTratado[0]) # Escolho o elemento 0 da lista que é o texto inserido

    cv.imwrite("ImgCriptografada.png",imgCopia) # Salvando uma cópia da imagem criptografada
else: # Caso passe dos limites da imagem
    print("O tamanho da mensagem passou do número de pixeis da imagem")