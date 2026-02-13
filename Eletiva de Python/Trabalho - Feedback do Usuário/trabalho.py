import numpy as np
import tkinter as tk
import matplotlib.pyplot as plt
import pandas as pd
import csv

class Usuario:
    def __init__ (self, nome, idade, uf, sexo, frequencia_de_uso, conhece_produto, nota, recomendacao):
        self.nome = nome # Str
        self.idade = idade # Int
        self.sexo = sexo # Str
        self.uf = uf # Str
        self.frequencia_de_uso = frequencia_de_uso # Str
        self.conhece_produto = conhece_produto # Str
        self.nota = nota # Int
        self.recomendacao = recomendacao # Int

global nome_arquivo
nome_arquivo = "usuarios.csv"

def validar_num(valor): return valor.isdigit() or valor == ""

# Verificar Senha

def verificar_senha():
    usuario = entrada_usuario.get()
    senha = entrada_senha.get()

    if usuario == "admin" and senha == "admin":
        janela_senha.destroy()
        abrir_janela_administrador()
    else:
        tk.Label(janela_senha, text="Usuário ou senha inválidos", font=("Arial", 12), fg="red", bg="black").place(relx=0.5, rely=0.75, anchor="center")

# Limpar Campo

def limpar_campo():
    nomeInput.delete(0,  tk.END)
    idadeInput.delete(0, tk.END)
    ufSelecionada.set(" ")
    sexoSelecionado.set(" ")
    frequenciaSelecionada.set(" ")
    origemSelecionada.set(" ")
    notaSelecionada.set(0)
    recomendacaoSelencionada.set(0)

# Função Botão

def confirmar():
    nome = nomeInput.get()
    idade = idadeInput.get()
    try:
        idade = int(idade)
    except:
        idade = None
    uf = ufSelecionada.get()
    sexo = sexoSelecionado.get()
    frequencia = frequenciaSelecionada.get()
    origem = origemSelecionada.get()
    nota = notaSelecionada.get()
    recomendacao = recomendacaoSelencionada.get()

    if nome == "" or idade == "" or uf == " " or sexo == " " or frequencia == " " or origem == " " or nota == 0 or recomendacao == 0 or idade is None:
        feedbackTxT.config(text="Preencha todos os campos!")
    elif (idade < 14 or idade > 100) and idade is not None:
        feedbackTxT.config(text="Idade inválida! Deve ser entre 14 e 100 anos")
    else:
        feedbackTxT.config(text="Usuário cadastrado com sucesso", fg="green")
        usuario = Usuario(nome, idade, uf, sexo, frequencia, origem, nota, recomendacao)
        limpar_campo()
        salvar(nome_arquivo, usuario)
        analisar_dados()

# Salvar no Excel

def salvar(nome_arquivo, usuario):
    arquivo = open(nome_arquivo, "a")
    if arquivo.tell() == 0:
        arquivo.write(f"Nome;Idade;UF;Sexo;Frequencia de Uso;Conhece Produto;Nota;Recomendacao\n")
    arquivo.write(f"{usuario.nome};{usuario.idade};{usuario.uf};{usuario.sexo};{usuario.frequencia_de_uso};{usuario.conhece_produto};{usuario.nota};{usuario.recomendacao}\n")
    arquivo.close()

# Analisar Dados

def analisar_dados():
    dados = pd.read_csv(nome_arquivo, sep=";", encoding="ISO-8859-1")
    dados.fillna(0, inplace=True)
    return dados

# Janela Administrador

def abrir_janela_administrador():
    analisar_dados()
    janela_adm = tk.Toplevel()
    janela_adm.title("Gráficos")
    janela_adm.geometry("480x480")
    janela_adm.config(bg="Black")

    # Gráfico Idade
    botaoIdade = tk.Button(janela_adm, text="Gráfico Idade", font=("Arial", 12), command=grafIdade)
    botaoIdade.place(relx=0.5, rely=0.05, anchor="n", width=240, height=40)

    # Gráfico UF
    botaoUF = tk.Button(janela_adm, text="Gráfico UF", font=("Arial", 12), command=grafUF)
    botaoUF.place(relx=0.5, rely=0.18, anchor="n", width=240, height=40)

    # Gráfico Sexo
    botaoSexo = tk.Button(janela_adm, text="Gráfico Sexo", font=("Arial", 12), command=grafSexo)
    botaoSexo.place(relx=0.5, rely=0.31, anchor="n", width=240, height=40)

    # Gráfico Frequencia
    botaoFrequencia = tk.Button(janela_adm, text="Gráfico Frequencia", font=("Arial", 12), command=grafFrequencia)
    botaoFrequencia.place(relx=0.5, rely=0.44, anchor="n", width=240, height=40)

    # Gráfico Origem
    botaoOrigem = tk.Button(janela_adm, text="Gráfico Origem", font=("Arial", 12), command=grafOrigem)
    botaoOrigem.place(relx=0.5, rely=0.57, anchor="n", width=240, height=40)

    # Gráfico Nota
    botaoNota = tk.Button(janela_adm, text="Gráfico Nota", font=("Arial", 12), command=grafNota)
    botaoNota.place(relx=0.5, rely=0.70, anchor="n", width=240, height=40)

    # Gráfico Recomendacao
    botaoRecomendacao = tk.Button(janela_adm, text="Gráfico Recomendacao", font=("Arial", 12), command=grafRecomendacao)
    botaoRecomendacao.place(relx=0.5, rely=0.83, anchor="n", width=240, height=40)

    janela_adm.mainloop()

# Janela Senha

def abrir_janela_senha():
    global entrada_senha, entrada_usuario, janela_senha
    janela_senha = tk.Toplevel()
    janela_senha.title("Senha")
    janela_senha.geometry("360x240")
    janela_senha.config(bg="Black")
    tk.Label(janela_senha, text="Usuário: ", font=("Arial", 12), fg="white", bg="black").place(relx=0.5, rely=0.1, anchor="center")

    entrada_usuario = tk.Entry(janela_senha, font=("Arial", 12))
    entrada_usuario.place(relx=0.5, rely=0.2, anchor="center", width=120)

    tk.Label(janela_senha, text="Senha: ", font=("Arial", 12), fg="white", bg="black").place(relx=0.5, rely=0.3, anchor="center")

    entrada_senha = tk.Entry(janela_senha, font=("Arial", 12), show="*")
    entrada_senha.place(relx=0.5, rely=0.4, anchor="center", width=120)

    botao = tk.Button(janela_senha, text="OK", font=("Arial", 12), command=verificar_senha).place(relx=0.5, rely=0.6, anchor="center")

# Mostrar gráficos:

def grafGenerico(dados, titulo, xlabel, ylabel, color, edgecolor):
    dados.plot(kind="bar", color=color, edgecolor=edgecolor)
    plt.xlabel(xlabel)
    plt.ylabel(ylabel)
    plt.title(titulo)
    plt.tight_layout()
    plt.xticks(rotation=45)
    plt.show()

def grafIdade():
    dados = analisar_dados()
    dadosIdade = dados["Idade"]
    plt.hist(dadosIdade, bins=25, color="blue", edgecolor="black")
    plt.xlabel("Idade")
    plt.ylabel("Quantidade")
    plt.title("Idade dos Usuários")
    plt.tight_layout()
    plt.show()

def grafUF():
    dados = analisar_dados()
    dadosUF = dados["UF"].value_counts()
    grafGenerico(dadosUF, "UF dos Usuários", "UF", "Quantidade", "green", "black")

def grafSexo():
    dados = analisar_dados()
    dadosSexo = dados["Sexo"].value_counts()
    plt.pie(dadosSexo, labels=dadosSexo.index, autopct="%1.1f%%", startangle=140)
    plt.title("Sexo dos Usuários")
    plt.axis("equal")
    plt.tight_layout()
    plt.xticks(rotation=45)
    plt.show()

def grafFrequencia():
    dados = analisar_dados()
    dadosFrequencia = dados["Frequencia de Uso"].value_counts()
    grafGenerico(dadosFrequencia, "Frequência de Uso", "Frequência", "Quantidade", "red", "black")

def grafOrigem():
    dados = analisar_dados()
    dadosOrigem = dados["Conhece Produto"].value_counts()
    grafGenerico(dadosOrigem, "De onde conhece o Produto?", "Origem", "Quantidade", "purple", "black")
    
def grafNota():
    dados = analisar_dados()
    dadosNota = dados["Nota"].value_counts()
    grafGenerico(dadosNota, "Nota do Produto", "Nota", "Quantidade", "orange", "black")

def grafRecomendacao():
    dados = analisar_dados()
    dadosRecomendacao = dados["Recomendacao"].value_counts()
    grafGenerico(dadosRecomendacao, "Recomendação do Produto", "Recomendação", "Quantidade", "yellow", "black")


# Inicializando Arquivo para salvar:

janela = tk.Tk()

# CONFIG. JANELA

janela.title("Feedback do Usuário")
janela.geometry("480x640")
janela.config(bg="Black")

# NOME

nomeTxt = tk.Label(text = "Nome: ",
                  foreground="white",
                  background="black",
                  font=("Arial", 12))
nomeTxt.pack()
nomeTxt.place(relx=0.05, rely=0.05, anchor="w")

nomeInput = tk.Entry(font=("Arial", 12))
nomeInput.place(relx=0.05, rely=0.1, anchor="w", width=180)

# IDADE

idadeTxt = tk.Label(text = "Idade: ",
                  foreground="white",
                  background="black",
                  font=("Arial", 12))
idadeTxt.pack()
idadeTxt.place(relx=0.5, rely=0.05, anchor="w")

validar = janela.register(validar_num)
idadeInput = tk.Entry(font=("Arial", 12), validate="key", validatecommand=(validar, "%P"))
idadeInput.place(relx=0.5, rely=0.1, anchor="w", width=60)

# UF

ufTxt = tk.Label(text = "UF: ",
                  foreground="white",
                  background="black",
                  font=("Arial", 12))
ufTxt.pack()
ufTxt.place(relx=0.70, rely=0.05, anchor="w")

ufs = ["AC", "AL", "AM", "AP", "BA", "CE", "DF", "ES", "GO", "MA", "MG", "MS", "MT", "PA", "PB", "PE", "PI", "PR", "RJ", "RN", "RO", "RR", "RS", "SC", "SE", "SP", "TO"]

ufSelecionada = tk.StringVar(value = " ") # Valor inicial, que aparece primeiro
ufInput = tk.OptionMenu(janela, ufSelecionada, *ufs)
ufInput.config(font=("Arial", 12))
ufInput.place(relx=0.70, rely=0.1, anchor="w", width=100, height=24)

# SEXO

sexoTxt = tk.Label(text = "Sexo: ",
                  foreground="white",
                  background="black",
                  font=("Arial", 12))
sexoTxt.pack()
sexoTxt.place(relx=0.05, rely=0.15, anchor="w")

sexo = ["Masculino", "Feminino", "Outro", "Prefiro nao informar"]
sexoSelecionado = tk.StringVar(value=" ")
sexoInput = tk.OptionMenu(janela, sexoSelecionado, *sexo)
sexoInput.config(font=("Arial", 12))
sexoInput.place(relx=0.05, rely=0.20, anchor="w", width=170, height=24)

# FREQUÊNCIA DE USO

frequenciaTxt = tk.Label(text = "Frequência de Uso: ",
                  foreground="white",
                  background="black",
                  font=("Arial", 12))
frequenciaTxt.pack()
frequenciaTxt.place(relx=0.5, rely=0.15, anchor="w")

opcoesFrequencia = ["Diariamente", "Semanalmente", "Quinzenalmente", "Mensalmente", "Raramente", "Nunca"]
frequenciaSelecionada = tk.StringVar(value=" ")

inputFrequencia = tk.OptionMenu(janela, frequenciaSelecionada, *opcoesFrequencia)
inputFrequencia.config(font=("Arial", 12))
inputFrequencia.place(relx=0.5, rely=0.20, anchor="w", width=170, height=24)

# DE ONDE CONHECE?

origemTxt = tk.Label(text = "De onde conhece? ",
                  foreground="white",
                  background="black",
                  font=("Arial", 12))
origemTxt.place(relx=0.05, rely=0.25, anchor="w")

opcoesOrigem = ["Amigos", "Midias Sociais", "Publicidade", "Busca na Internet", "Outros", "TV", "Radio"]
origemSelecionada = tk.StringVar(value=" ")

inputOrigem = tk.OptionMenu(janela, origemSelecionada, *opcoesOrigem)
inputOrigem.config(font=("Arial", 12))
inputOrigem.place(relx=0.05, rely=0.30, anchor="w", width=170, height=24)

# LABEL PARA RADIO

label1 = tk.Label(janela, text="1", font=("Arial", 12), fg="white", bg="black")
label1.place(relx=0.53, rely=0.35, anchor="w")
label2 = tk.Label(janela, text="2", font=("Arial", 12), fg="white", bg="black")
label2.place(relx=0.63, rely=0.35, anchor="w")
label3 = tk.Label(janela, text="3", font=("Arial", 12), fg="white", bg="black")
label3.place(relx=0.73, rely=0.35, anchor="w")
label4 = tk.Label(janela, text="4", font=("Arial", 12), fg="white", bg="black")
label4.place(relx=0.83, rely=0.35, anchor="w")
label5 = tk.Label(janela, text="5", font=("Arial", 12), fg="white", bg="black")
label5.place(relx=0.93, rely=0.35, anchor="w")

# NOTA

notaTxt = tk.Label(text = "Qual nota daria ao produto? ",
                  foreground="white",
                  background="black",
                  font=("Arial", 12))
notaTxt.place(relx=0.05, rely=0.4, anchor="w")

notaSelecionada = tk.IntVar()
notaSelecionada.set(0)

radio1 = tk.Radiobutton(janela, variable=notaSelecionada, value=1, font=("Arial", 12), bg="Black")
radio1.place(relx=0.53, rely=0.4, anchor="w")
radio2 = tk.Radiobutton(janela, variable=notaSelecionada, value=2, font=("Arial", 12), bg="Black")
radio2.place(relx=0.63, rely=0.4, anchor="w")
radio3 = tk.Radiobutton(janela, variable=notaSelecionada, value=3, font=("Arial", 12), bg="Black")
radio3.place(relx=0.73, rely=0.4, anchor="w")
radio4 = tk.Radiobutton(janela, variable=notaSelecionada, value=4, font=("Arial", 12), bg="Black")
radio4.place(relx=0.83, rely=0.4, anchor="w")
radio5= tk.Radiobutton(janela, variable=notaSelecionada, value=5, font=("Arial", 12), bg="Black")
radio5.place(relx=0.93, rely=0.4, anchor="w")

# RECOMENDAÇÃO

recomendacaoTxt = tk.Label(text = "Qual a chance de recomendar? ",
                  foreground="white",
                  background="black",
                  font=("Arial", 12))
recomendacaoTxt.place(relx=0.05, rely=0.45, anchor="w")

recomendacaoSelencionada = tk.IntVar()
recomendacaoSelencionada.set(0)

radio6 = tk.Radiobutton(janela, variable=recomendacaoSelencionada, value=1, font=("Arial", 12), bg="Black")
radio6.place(relx=0.53, rely=0.45, anchor="w")
radio7 = tk.Radiobutton(janela, variable=recomendacaoSelencionada, value=2, font=("Arial", 12), bg="Black")
radio7.place(relx=0.63, rely=0.45, anchor="w")
radio8 = tk.Radiobutton(janela, variable=recomendacaoSelencionada, value=3, font=("Arial", 12), bg="Black")
radio8.place(relx=0.73, rely=0.45, anchor="w")
radio9 = tk.Radiobutton(janela, variable=recomendacaoSelencionada, value=4, font=("Arial", 12), bg="Black")
radio9.place(relx=0.83, rely=0.45, anchor="w")
radio10 = tk.Radiobutton(janela, variable=recomendacaoSelencionada, value=5, font=("Arial", 12), bg="Black")
radio10.place(relx=0.93, rely=0.45, anchor="w")


# BOTÃO OK

botao = tk.Button(janela, text="OK", font=("Arial", 12), command=confirmar)
botao.place(relx=0.5, rely=0.6, anchor="center", width=120, height=40)

# FEEDBACK

global feedbackTxT
feedbackTxT = tk.Label(janela, text="", font=("Arial", 12), fg="red", bg="black")
feedbackTxT.place(relx=0.5, rely=0.65, anchor="center")

# BOTÃO ADMINISTRADOR

botao = tk.Button(janela, text="Gráficos", font=("Arial", 12), command=abrir_janela_senha)
botao.place(relx=0.5, rely=0.8, anchor="center", width=120, height=40)

janela.mainloop()