from sympy import symbols, diff, lambdify, sin, cos, tan, exp, log, sqrt, pi, E
from sympy.parsing.sympy_parser import (
    parse_expr,
    standard_transformations,
    implicit_multiplication_application,
    convert_xor,
)

from errors.erro_sintaxe_equacao_error import ErroSintaxeDaEquacaoError
from errors.opcao_invalida_error import OpcaoInvalidaError
from .bissecao import Bissecao
from .newton_raphson import NewtonRaphson

def parse_funcao(func):
    x = symbols("x")

    permitido = {
        "x": x,
        "sin": sin,
        "cos": cos,
        "tan": tan,
        "exp": exp,
        "log": log,
        "sqrt": sqrt,
        "pi": pi,
        "E": E,
    }

    transformations = standard_transformations + (
        implicit_multiplication_application,  # permite 5x, 2(x+1), (x+1)(x-1), xsin(x)
        convert_xor,  # converte ^ para **
    )

    try:
        f_sym = parse_expr(func.strip(), transformations=transformations, local_dict=permitido, evaluate=True)
    except Exception as e:
        raise ValueError(f"Expressão inválida: {e}")

    f_lambda = lambdify(x, f_sym, modules="numpy")
    df_lambda = lambdify(x, diff(f_sym, x), modules="numpy")

    return f_lambda, df_lambda

class Calculo:

    def __init__(self, expr, ui):
        try:
            self.f, self.df = parse_funcao(expr)
        except ValueError as e:
            raise ErroSintaxeDaEquacaoError("Sintaxe da equação foi inserida incorretamente.")

        self.ui = ui
        self.pt1 = None
        self.pt2 = None
        self.x0 = None
        self.erro = None
        self.erro_max = None
        self.raiz = None
        self.tabela = None

    def run_bissecao(self):
        bi = Bissecao(self.f)

        print("Ponto 1:")
        self.pt1 = self.ui.input_ponto()
        print("Ponto 2:")
        self.pt2 = self.ui.input_ponto()
        self.erro = self.ui.input_erro()

        bi_res = bi.bissecao(self.pt1, self.pt2, self.erro)
        bi_raiz = bi_res[0]
        bi_iter = bi_res[1]
        bi_tabela = bi_res[2]
        self.raiz = bi_raiz
        print(f"Raiz mais aproximada da funcao: {bi_raiz} | Número de iterações: {bi_iter}")
        self.tabela = bi_tabela

    def run_newton(self):
        nr = NewtonRaphson(self.f, self.df)

        print("Primeira estimativa:")
        self.pt1 = self.ui.input_ponto()
        self.pt2 = self.pt1
        self.x0 = self.pt1
        self.erro_max = self.ui.input_erro()

        nr_res = nr.newton_raphson(self.x0, self.erro_max, 100)
        nr_raiz = nr_res[0]
        nr_iter = nr_res[1]
        nr_tabela = nr_res[2]
        self.raiz = nr_raiz
        print(f"Raiz mais aproximada da funcao: {nr_raiz} | Número de iterações: {nr_iter}")
        self.tabela = nr_tabela

    def run(self, opcao):
        match opcao:
            case "1":
                self.run_bissecao()
            case "2":
                self.run_newton()
            case _:
                raise OpcaoInvalidaError("Opção Inválida!")