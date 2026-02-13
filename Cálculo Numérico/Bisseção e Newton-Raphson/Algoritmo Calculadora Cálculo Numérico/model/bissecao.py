from errors.intervalo_sem_raiz_error import IntervaloSemRaizError

class Bissecao:

    def __init__(self, f):
        self.f = f

    def bissecao(self,a,b,erro):
        tabela = []
        fa = self.f(a)
        fb = self.f(b)
        i = 0
        cp = 1000

        if fa * fb > 0:
            raise IntervaloSemRaizError(f"Não há raízes no intervalo [{a}, {b}].")

        c = None
        while cp > erro:
            i += 1
            c_antigo = c
            c = (a+b)/2
            fc = self.f(c)

            if fc * fa < 0:
                b = c
                fb = self.f(b)
            elif fc * fb < 0:
                a = c
                fa = self.f(a)
            else:
                raiz = c
                break

            if c_antigo is not None:
                cp = abs((c-c_antigo)/c)*100

            dicionario = {
                'i': i, 'a': a, 'b': b, 'c': c,
                'f(a)': fa, 'f(b)': fb, 'f(c)': fc, 'Erro': cp
            }
            tabela.append(dicionario)

        raiz = c
        return raiz, i, tabela