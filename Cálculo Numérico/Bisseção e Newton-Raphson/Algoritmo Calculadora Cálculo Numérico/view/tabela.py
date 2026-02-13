import pandas as pd

class Tabela:
    def __init__(self, dicionario):
        self.df = None
        self.dicionario = dicionario

    def criar_tabela(self):
        self.df = pd.DataFrame(self.dicionario)

    def imprimir_tabela(self):
        print(self.df)