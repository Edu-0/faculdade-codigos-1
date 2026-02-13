import tkinter as tk
from tkinter import ttk, messagebox, filedialog

from model.calculos import parse_funcao
from model.bissecao import Bissecao
from model.newton_raphson import NewtonRaphson

from errors.divisao_por_zero_error import DivisaoPorZeroError
from errors.erro_sintaxe_equacao_error import ErroSintaxeDaEquacaoError
from errors.intervalo_sem_raiz_error import IntervaloSemRaizError
from errors.solucao_divergente_error import SolucaoDivergenteError

# matplotlib para o gráfico
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
from matplotlib.figure import Figure
import numpy as np


class App:
    def __init__(self, master: tk.Tk):
        self.master = master
        self.master.title("Calculadora para Cálculo Numérico")
        self.master.geometry("560x460")

        # Estado compartilhado
        self.func_str = tk.StringVar()
        self.metodo = tk.StringVar(value="bissecao")
        self.f = None
        self.df = None

        # Resultados
        self.raiz = None
        self.iteracoes = None
        self.erro_final = None
        self.tabela = []
        self.intervalo_bi = None  # (a,b) para bisseção
        self.x0_nr = None

        # Tema (light/dark)
        self.theme_mode = tk.StringVar(value="dark")  # "light" ou "dark"
        self.style = ttk.Style()
        try:
            self.style.theme_use("clam")
        except Exception:
            pass
        self._setup_style()  # aplica o tema inicial

        self._build_main()

    # ... existing code ...
    def _get_palette(self):
        # Paletas cuidadosamente escolhidas para contraste
        if self.theme_mode.get() == "light":
            return {
                "bg": "#F7F7FB",            # fundo geral pastel
                "surface": "#FFFFFF",       # cartões/superfícies
                "accent": "#7CB7B8",        # teal pastel
                "accent2": "#C7A3E2",       # lilás pastel
                "text": "#1F2430",          # texto primário escuro
                "muted": "#5B6275",         # texto secundário
                "entry_bg": "#FFFFFF",
                "entry_fg": "#1F2430",
                "border": "#D9DCE6",
                "focus": "#6AA6A7",
                "tree_bg": "#FFFFFF",
                "tree_alt": "#F0F3FA",
                "tree_head_bg": "#E8ECF7",
                "plot_face": "#FFFFFF",
                "plot_axes": "#FAFCFF",
                "plot_line": "#6A8FD7",     # azul suave
                "plot_zero": "#9AA3B2",
                "plot_point": "#D47BAA",    # rosa suave
            }
        else:
            return {
                "bg": "#0B0F14",            # fundo dark
                "surface": "#11161F",       # superfícies
                "accent": "#00FFC6",        # neon turquesa
                "accent2": "#FF00AA",       # neon magenta
                "text": "#E6F3FF",          # texto claro
                "muted": "#9BB3C7",
                "entry_bg": "#0B0F14",
                "entry_fg": "#E6F3FF",
                "border": "#1F2A38",
                "focus": "#00FFC6",
                "tree_bg": "#0E141C",
                "tree_alt": "#141C27",
                "tree_head_bg": "#182231",
                "plot_face": "#0B0F14",
                "plot_axes": "#0E141C",
                "plot_line": "#00FFC6",     # neon
                "plot_zero": "#3B4B5E",
                "plot_point": "#FF00AA",    # neon
            }

    def _setup_style(self):
        p = self._get_palette()

        # Fundo da janela raiz
        self.master.configure(bg=p["bg"])

        # Ajuste base
        s = self.style
        # Frames
        s.configure("TFrame", background=p["bg"])
        s.configure("Card.TFrame", background=p["surface"])

        # Labels
        s.configure("TLabel", background=p["bg"], foreground=p["text"])
        s.configure("Muted.TLabel", background=p["bg"], foreground=p["muted"])
        s.configure("Title.TLabel", background=p["bg"], foreground=p["text"], font=("Segoe UI", 14, "bold"))

        # Buttons
        s.configure("TButton",
                    background=p["surface"],
                    foreground=p["text"],
                    borderwidth=0,
                    padding=8)
        s.map("TButton",
              background=[("active", p["accent"])],
              foreground=[("active", "#0B0F14" if self.theme_mode.get() == "light" else "#0B0F14")])

        # Radiobuttons
        s.configure("TRadiobutton", background=p["bg"], foreground=p["text"])
        s.map("TRadiobutton", foreground=[("active", p["accent"])])

        # Entry
        s.configure("TEntry",
                    fieldbackground=p["entry_bg"],
                    background=p["entry_bg"],
                    foreground=p["entry_fg"],
                    bordercolor=p["border"],
                    lightcolor=p["focus"],
                    darkcolor=p["border"],
                    padding=6)

        # Treeview
        s.configure("Treeview",
                    background=p["tree_bg"],
                    fieldbackground=p["tree_bg"],
                    foreground=p["text"],
                    rowheight=24,
                    bordercolor=p["border"])
        s.map("Treeview", background=[("selected", p["accent"])],
              foreground=[("selected", "#0B0F14")])
        s.configure("Treeview.Heading",
                    background=p["tree_head_bg"],
                    foreground=p["text"],
                    relief="flat",
                    padding=6)
        s.map("Treeview.Heading",
              background=[("active", p["accent"])])

        # Separators, etc.
        s.configure("TSeparator", background=p["border"])

    def _toggle_theme(self):
        self.theme_mode.set("light" if self.theme_mode.get() == "dark" else "dark")
        self._setup_style()
        # Atualiza cores de janelas filhas já abertas
        for win in self.master.winfo_children():
            if isinstance(win, tk.Toplevel):
                self._apply_toplevel(win)

    def _apply_toplevel(self, win: tk.Toplevel):
        p = self._get_palette()
        win.configure(bg=p["bg"])
        # Ajuste também widgets Tk (não-ttk), se existirem
        for child in win.winfo_children():
            if isinstance(child, tk.Frame):
                child.configure(bg=p["bg"])

    # ... existing code ...
    def _build_main(self):
        frm_root = ttk.Frame(self.master, padding=16, style="TFrame")
        frm_root.pack(fill="both", expand=True)

        # Header com título e botão de tema
        hdr = ttk.Frame(frm_root, style="TFrame")
        hdr.pack(fill="x", pady=(0, 10))

        lbl_title = ttk.Label(hdr, text="Calculadora para Cálculo Numérico", style="Title.TLabel")
        lbl_title.pack(side="left")

        def theme_btn_text():
            return "Modo: Claro" if self.theme_mode.get() == "dark" else "Modo: Escuro"

        btn_theme = ttk.Button(hdr, text=theme_btn_text(), command=lambda: (self._toggle_theme(), btn_theme.config(text=theme_btn_text())))
        btn_theme.pack(side="right")

        card = ttk.Frame(frm_root, padding=16, style="Card.TFrame")
        card.pack(fill="both", expand=True)

        # Expressão
        lbl_expr = ttk.Label(card, text="Insira a fórmula (em x):", style="TLabel")
        lbl_expr.pack(anchor="w")
        ent_expr = ttk.Entry(card, textvariable=self.func_str)
        ent_expr.pack(fill="x", pady=(2, 10))
        ent_expr.insert(0, "")

        # Método
        lbl_met = ttk.Label(card, text="Escolha o método de resolução:", style="TLabel")
        lbl_met.pack(anchor="w", pady=(6, 2))

        frm_radios = ttk.Frame(card, style="TFrame")
        frm_radios.pack(anchor="w", pady=(0, 10))
        ttk.Radiobutton(frm_radios, text="Bisseção", value="bissecao", variable=self.metodo).grid(row=0, column=0, padx=(0, 20))
        ttk.Radiobutton(frm_radios, text="Newton-Raphson", value="newton", variable=self.metodo).grid(row=0, column=1)

        btn_ok = ttk.Button(card, text="OK!", command=self._on_main_ok)
        btn_ok.pack(pady=10)

        # Rodapé
        ttk.Label(card, text="Observação: use funções do SymPy (ex.: sin, cos, exp, log, sqrt).", style="Muted.TLabel").pack(anchor="w", pady=(20, 0))

    # ... existing code ...

    def _parse_func(self):
        expr = self.func_str.get().strip()
        if not expr:
            raise ErroSintaxeDaEquacaoError("Informe uma fórmula antes de continuar.")
        try:
            self.f, self.df = parse_funcao(expr)
        except ValueError:
            # parse_funcao já converte para ValueError; aqui normalizamos para nossa exceção
            raise ErroSintaxeDaEquacaoError("Sintaxe da equação foi inserida incorretamente.")

    def _on_main_ok(self):
        try:
            self._parse_func()
        except ErroSintaxeDaEquacaoError as e:
            messagebox.showerror("Erro", str(e), parent=self.master)
            return

        metodo = self.metodo.get()
        if metodo == "bissecao":
            self._janela_bissecao()
        elif metodo == "newton":
            self._janela_newton()
        else:
            messagebox.showerror("Erro", "Opção Inválida.", parent=self.master)

    # ... existing code ...
    def _janela_bissecao(self):
        win = tk.Toplevel(self.master)
        win.title("Bisseção")
        win.geometry("420x340")
        win.transient(self.master)
        win.grab_set()
        self._apply_toplevel(win)

        a_var = tk.StringVar()
        b_var = tk.StringVar()
        erro_var = tk.StringVar(value="0.01")

        frm = ttk.Frame(win, padding=16, style="TFrame")
        frm.pack(fill="both", expand=True)

        ttk.Label(frm, text="Insira o ponto 1 (a):").pack(anchor="w")
        ttk.Entry(frm, textvariable=a_var).pack(fill="x", pady=(2, 10))

        ttk.Label(frm, text="Insira o ponto 2 (b):").pack(anchor="w")
        ttk.Entry(frm, textvariable=b_var).pack(fill="x", pady=(2, 10))

        ttk.Label(frm, text="Insira o erro máximo (%):").pack(anchor="w")
        ttk.Entry(frm, textvariable=erro_var).pack(fill="x", pady=(2, 10))

        def on_ok():
            try:
                a = float(a_var.get())
                b = float(b_var.get())
                erro = float(erro_var.get())
                if erro <= 0:
                    raise ValueError("Erro máximo deve ser positivo.")
                if a == b:
                    raise ValueError("Os pontos a e b devem ser diferentes.")
                solver = Bissecao(self.f)
                raiz, k, tabela = solver.bissecao(a, b, erro)
                # erro final: pegue o último erro registrado (se existir)
                if tabela:
                    erro_final = tabela[-1].get("Erro", None)
                else:
                    erro_final = 0.0
                self.raiz = float(raiz)
                self.iteracoes = int(k)
                self.erro_final = float(erro_final) if erro_final is not None else None
                self.tabela = tabela
                self.intervalo_bi = (a, b)
            except IntervaloSemRaizError as e:
                messagebox.showerror("Erro", str(e), parent=win)
                return
            except ValueError as e:
                messagebox.showerror("Erro", str(e), parent=win)
                return
            except Exception as e:
                messagebox.showerror("Erro", f"Erro Desconhecido: {e}", parent=win)
                return

            win.destroy()
            self._janela_resultado("bissecao")

        ttk.Button(frm, text="OK!", command=on_ok).pack(pady=8)

    # ... existing code ...
    def _janela_newton(self):
        win = tk.Toplevel(self.master)
        win.title("Newton-Raphson")
        win.geometry("420x280")
        win.transient(self.master)
        win.grab_set()
        self._apply_toplevel(win)

        x0_var = tk.StringVar()
        erro_var = tk.StringVar(value="0.01")

        frm = ttk.Frame(win, padding=16, style="TFrame")
        frm.pack(fill="both", expand=True)

        ttk.Label(frm, text="Insira a primeira estimativa (x0):").pack(anchor="w")
        ttk.Entry(frm, textvariable=x0_var).pack(fill="x", pady=(2, 10))

        ttk.Label(frm, text="Insira o erro máximo (%):").pack(anchor="w")
        ttk.Entry(frm, textvariable=erro_var).pack(fill="x", pady=(2, 10))

        def on_ok():
            try:
                x0 = float(x0_var.get())
                erro_max = float(erro_var.get())
                if erro_max <= 0:
                    raise ValueError("Erro máximo deve ser positivo.")
                solver = NewtonRaphson(self.f, self.df)
                raiz, k, tabela, erro_final = solver.newton_raphson(x0, erro_max, 100)
                self.raiz = float(raiz)
                self.iteracoes = int(k)
                self.erro_final = float(erro_final)
                self.tabela = tabela
                self.x0_nr = x0
            except DivisaoPorZeroError as e:
                messagebox.showerror("Erro", str(e), parent=win)
                return
            except SolucaoDivergenteError as e:
                messagebox.showerror("Erro", str(e), parent=win)
                return
            except ValueError as e:
                messagebox.showerror("Erro", str(e), parent=win)
                return
            except Exception as e:
                messagebox.showerror("Erro", f"Erro Desconhecido: {e}", parent=win)
                return

            win.destroy()
            self._janela_resultado("newton")

        ttk.Button(frm, text="OK!", command=on_ok).pack(pady=8)

    # ... existing code ...
    def _janela_resultado(self, metodo: str):
        win = tk.Toplevel(self.master)
        win.title("Resultado")
        win.geometry("540x280")
        win.transient(self.master)
        win.grab_set()
        self._apply_toplevel(win)

        frm = ttk.Frame(win, padding=16, style="TFrame")
        frm.pack(fill="both", expand=True)

        ttk.Label(frm, text="Resultado", style="Title.TLabel").pack(anchor="w", pady=(0, 10))

        # Campos de resultado
        raiz_str = f"{self.raiz:.10g}" if self.raiz is not None else "-"
        it_str = str(self.iteracoes) if self.iteracoes is not None else "-"
        err_str = f"{self.erro_final:.6g} %" if (self.erro_final is not None) else "-"

        row = ttk.Frame(frm, style="TFrame")
        row.pack(fill="x", pady=2)
        ttk.Label(row, text="Raiz mais aproximada da função:").pack(side="left")
        ttk.Label(row, text=raiz_str, font=("Segoe UI", 10, "bold")).pack(side="right")

        row = ttk.Frame(frm, style="TFrame")
        row.pack(fill="x", pady=2)
        ttk.Label(row, text="Nº de iterações:").pack(side="left")
        ttk.Label(row, text=it_str, font=("Segoe UI", 10, "bold")).pack(side="right")

        row = ttk.Frame(frm, style="TFrame")
        row.pack(fill="x", pady=2)
        ttk.Label(row, text="Erro final:").pack(side="left")
        ttk.Label(row, text=err_str, font=("Segoe UI", 10, "bold")).pack(side="right")

        # Botões
        btns = ttk.Frame(frm, style="TFrame")
        btns.pack(fill="x", pady=(12, 0))

        ttk.Button(btns, text="Mostrar gráfico", command=lambda: self._janela_grafico(metodo)).pack(side="left")
        ttk.Button(btns, text="Memorial de cálculo", command=lambda: self._janela_memorial(metodo)).pack(side="left", padx=8)
        ttk.Button(btns, text="Voltar", command=win.destroy).pack(side="right")

    # ... existing code ...
    def _janela_grafico(self, metodo: str):
        win = tk.Toplevel(self.master)
        win.title("Gráfico")
        win.geometry("720x520")
        win.transient(self.master)
        win.grab_set()
        self._apply_toplevel(win)

        frm = ttk.Frame(win, padding=8, style="TFrame")
        frm.pack(fill="both", expand=True)

        # Define intervalo de plotagem
        if metodo == "bissecao" and self.intervalo_bi is not None:
            a, b = self.intervalo_bi
            x_min, x_max = min(a, b), max(a, b)
            # ampliar um pouco
            span = (x_max - x_min) if (x_max - x_min) > 0 else 1.0
            x_min -= 0.1 * span
            x_max += 0.1 * span
        else:
            r = self.raiz if self.raiz is not None else 0.0
            x_min, x_max = r - 10.0, r + 10.0

        xs = np.linspace(x_min, x_max, 800)
        try:
            ys = self.f(xs)
        except Exception:
            # fallback simples
            ys = np.array([self.f(float(x)) for x in xs])

        p = self._get_palette()

        fig = Figure(figsize=(6.5, 4.5), dpi=100)
        fig.patch.set_facecolor(p["plot_face"])
        ax = fig.add_subplot(111)
        ax.set_facecolor(p["plot_axes"])
        for spine in ax.spines.values():
            spine.set_color(p["muted"])
        ax.tick_params(colors=p["text"])
        ax.xaxis.label.set_color(p["text"])
        ax.yaxis.label.set_color(p["text"])
        ax.title.set_color(p["text"])

        ax.axhline(0, color=p["plot_zero"], linewidth=1)
        ax.plot(xs, ys, label="f(x)", color=p["plot_line"], linewidth=2)
        if self.raiz is not None:
            try:
                yr = self.f(self.raiz)
            except Exception:
                yr = 0.0
            ax.plot([self.raiz], [yr], marker="o", markersize=7, linestyle="None", color=p["plot_point"],
                    label=f"Raiz ~ {self.raiz:.6g}")
        ax.set_title("f(x)")
        ax.set_xlabel("x")
        ax.set_ylabel("f(x)")
        ax.grid(True, alpha=0.25, color=p["border"])
        leg = ax.legend()
        for text in leg.get_texts():
            text.set_color(p["text"])
        leg.get_frame().set_edgecolor(p["border"])
        leg.get_frame().set_facecolor(p["surface"])

        canvas = FigureCanvasTkAgg(fig, master=frm)
        canvas.draw()
        canvas.get_tk_widget().pack(fill="both", expand=True)

        def on_save():
            # Usa diálogo nativo para escolher local e nome do arquivo
            filename = filedialog.asksaveasfilename(
                parent=win,
                title="Salvar assets",
                defaultextension=".png",
                filetypes=[
                    ("PNG", "*.png"),
                    ("JPEG", "*.jpg *.jpeg"),
                    ("SVG", "*.svg"),
                    ("PDF", "*.pdf"),
                    ("Todos os arquivos", "*.*"),
                ],
                initialfile="grafico.png",
            )
            if not filename:
                return
            try:
                fig.savefig(filename, dpi=300, bbox_inches="tight", facecolor=fig.get_facecolor())
                messagebox.showinfo("Sucesso", f"Imagem salva em:\n{filename}", parent=win)
            except Exception as e:
                messagebox.showerror("Erro ao salvar", str(e), parent=win)

        btn_bar = ttk.Frame(frm, style="TFrame")
        btn_bar.pack(fill="x", pady=6)
        ttk.Button(btn_bar, text="Salvar assets", command=on_save).pack(side="right", padx=(0, 8))
        ttk.Button(btn_bar, text="Fechar", command=win.destroy).pack(side="right")

    def _janela_memorial(self, metodo: str):
        win = tk.Toplevel(self.master)
        win.title("Memorial de Cálculo")
        win.geometry("900x420")
        win.transient(self.master)
        win.grab_set()
        self._apply_toplevel(win)

        frm = ttk.Frame(win, padding=8, style="TFrame")
        frm.pack(fill="both", expand=True)

        # Configurações de colunas conforme método
        if metodo == "bissecao":
            columns = ["i", "a", "b", "c", "f(a)", "f(b)", "f(c)", "Erro"]
        else:
            columns = ["i", "xa", "f(xa)", "f'(xa)", "xn", "erro"]

        tree = ttk.Treeview(frm, columns=columns, show="headings", height=14)
        for col in columns:
            tree.heading(col, text=col)
            tree.column(col, anchor="center", width=110)

        # Scrollbars
        vsb = ttk.Scrollbar(frm, orient="vertical", command=tree.yview)
        hsb = ttk.Scrollbar(frm, orient="horizontal", command=tree.xview)
        tree.configure(yscrollcommand=vsb.set, xscrollcommand=hsb.set)

        tree.grid(row=0, column=0, sticky="nsew")
        vsb.grid(row=0, column=1, sticky="ns")
        hsb.grid(row=1, column=0, sticky="ew")

        frm.rowconfigure(0, weight=1)
        frm.columnconfigure(0, weight=1)

        # Alternância de cores por linha para legibilidade
        p = self._get_palette()
        tree.tag_configure("oddrow", background=p["tree_bg"])
        tree.tag_configure("evenrow", background=p["tree_alt"])

        # Popular dados
        for idx, row in enumerate(self.tabela or []):
            values = [row.get(col, "") for col in columns]
            # formatação numérica simples
            fmt_vals = []
            for v in values:
                if isinstance(v, (int, np.integer)):
                    fmt_vals.append(str(int(v)))
                elif isinstance(v, (float, np.floating)):
                    fmt_vals.append(f"{float(v):.8g}")
                else:
                    fmt_vals.append(str(v))
            tag = "evenrow" if idx % 2 == 0 else "oddrow"
            tree.insert("", "end", values=fmt_vals, tags=(tag,))

        ttk.Button(frm, text="Fechar", command=win.destroy).grid(row=2, column=0, sticky="e", pady=6)