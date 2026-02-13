from dado import Dado

enderecos = "1, 4, 8, 5, 20, 17, 19, 56, 9, 11, 4, 43, 5, 6, 9, 17"

cache = [None]*16 # Cache de objetos

dados = [Dado(int(e.strip())) for e in enderecos.split(",")]

tam = len(cache)

for i in range(len(dados)):
    # Pegando o endereço: dados[i].tag
    endereco = dados[i].tag
    endereco_cache = endereco % tam
    # Preciso fazer um endereco == cache[endereco_cache] -> Hit. Else: Miss
    print(endereco_cache)

    if dados[i] == cache[endereco_cache]:
        print(f"{endereco} - Acerto")
    else:
        cache[endereco_cache] = dados[i]
        print(f"{endereco} - Falta")

for i in range(len(cache)):
    if cache[i] != None:
        print(cache[i].tag)