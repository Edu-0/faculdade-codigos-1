from errors.divisao_por_zero_error import DivisaoPorZeroError
from errors.solucao_divergente_error import SolucaoDivergenteError

class NewtonRaphson:

    def __init__(self, f, df):
        self.f = f
        self.df = df

    def newton_raphson(self, x0, erro_max, iterm):
        # k: contador de iterações
        # erro: erro cometido, inicializado com um valor alto
        # xa: valor da iteração anterior, inicializado com a estimativa inicial

        # x0: Primeira estimativa para a raiz.
        # erro_max: Critério de precisão da estimativa (erro máximo aceitável em %).
        # iterm: Número máximo de iterações.

        tabela = []
        k = 0
        erro = 100000
        xa = x0
        xn = None

        # Loop principal do mé_todo de Newton
        while k < iterm and erro > erro_max:
            # Calcula a próxima aproximação (xn)
            fxa = self.f(xa)
            dfxa = self.df(xa)

            if dfxa == 0:
                raise DivisaoPorZeroError("Divisão por zero!")

            xn = xa - fxa / dfxa



            # Calcula o erro percentual
            erro = abs((xn-xa)/xn)*100

            # Atualiza a estimativa para a próxima iteração
            xa = xn

            # Incrementa o contador de iterações
            k += 1

            dicionario = {
                'i': k, 'xa': xa, 'f(xa)': fxa, 'f\'(xa)': dfxa, 'xn': xn, 'erro': erro
            }
            tabela.append(dicionario)

        # Verifica se o número máximo de iterações foi atingido
        if k >= iterm:
            raise SolucaoDivergenteError("Solução Divergente!")
        else: # Se erro foi menor que o erro máximo, o valor mais próximo da raiz
            raiz = xn

        # Retorna a raiz encontrada, o número de iterações e o erro final
        return raiz, k, tabela, erro