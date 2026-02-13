import matplotlib.pyplot as plt
import numpy as np

class Grafico:

    def __init__(self, raiz, funcao):
        if raiz is None:
            raise ValueError("ERRO: Raiz não definida.")
        pad = abs(0.5 * raiz)
        if pad == 0:
            pad = 1.0
        self.a = raiz - pad
        self.b = raiz + pad
        self.funcao = funcao


    def gerar_grafico(self):
        x = np.linspace(self.a, self.b)
        y = self.funcao(x)
        plt.figure(figsize=(10, 6))
        plt.plot(x, y)
        plt.grid(True)
        plt.xlabel("x")
        plt.ylabel("y")
        plt.title("Gráfico da Função de x")

        ymin, ymax = min(y), max(y)
        plt.ylim(min(ymin, 0), max(ymax, 0))  # garante que 0 esteja visível

        plt.show()