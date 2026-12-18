import tkinter as tk
from tkinter import ttk, messagebox
from datetime import datetime

class AppRebanho:
    def _init_(self, root):
        self.root = root
        self.root.title("Monitoramento de Rebanho")
        self.root.geometry("400x650")
        
        # DEFINIÇÃO DO TEMA ESCURO (PALETA DE CORES)
        self.BG_DARK = "#1E1E1E"       # Fundo principal
        self.CARD_BG = "#2D2D2D"       # Fundo dos campos e caixas
        self.TXT_COLOR = "#FFFFFF"     # Texto principal (Branco)
        self.TXT_MUTED = "#AAAAAA"     # Texto secundário (Cinza)
        self.ACCENT_GREEN = "#2E7D32"  # Verde escuro
        self.ACCENT_BLUE = "#1565C0"   # Azul escuro
        self.ACCENT_PURPLE = "#6A1B9A" # Roxo escuro
        self.ACCENT_ORANGE = "#EF6C00" # Laranja escuro

        # CONFIGURAÇÃO DE FONTE MODERNA
        self.FONT_MAIN = ("Segoe UI", 10)
        self.FONT_BOLD = ("Segoe UI", 10, "bold")
        self.FONT_TITLE = ("Segoe UI", 14, "bold")
        self.FONT_CODE = ("Consolas", 9)

        # Aplicando cor de fundo na janela principal
        self.root.configure(bg=self.BG_DARK)

        # Banco de dados em memória
        self.rebanho = {}

        # ESTILIZAÇÃO DO NOTEBOOK (ABAS) NO TEMA ESCURO
        style = ttk.Style()
        style.theme_use("default")
        style.configure("TNotebook", background=self.BG_DARK, borderwidth=0)
        style.configure("TNotebook.Tab", background="#333333", foreground=self.TXT_MUTED,
                        font=("Segoe UI", 9, "bold"), padding=[8, 6], borderwidth=0)
        style.map("TNotebook.Tab", 
                  background=[("selected", self.CARD_BG)], 
                  foreground=[("selected", self.TXT_COLOR)])

        # Controlador de telas (Abas)
        self.notebook = ttk.Notebook(root)
        self.notebook.pack(fill="both", expand=True, padx=8, pady=8)

        # Criando as 4 telas no tema escuro
        self.tela_cadastro = tk.Frame(self.notebook, bg=self.CARD_BG)
        self.tela_atualizacao = tk.Frame(self.notebook, bg=self.CARD_BG)
        self.tela_rel_individual = tk.Frame(self.notebook, bg=self.CARD_BG)
        self.tela_rel_geral = tk.Frame(self.notebook, bg=self.CARD_BG)

        self.notebook.add(self.tela_cadastro, text="Cadastro")
        self.notebook.add(self.tela_atualizacao, text="Atualizar")
        self.notebook.add(self.tela_rel_individual, text="Rel. Individual")
        self.notebook.add(self.tela_rel_geral, text="Visão Geral")

        # Construção das telas
        self._construir_tela_cadastro()
        self._construir_tela_atualizacao()
        self._construir_tela_relatorio_individual()
        self._construir_tela_relatorio_geral()

    def _criar_entry(self, parent):
        """Cria um campo de texto estilizado para o tema escuro."""
        return tk.Entry(parent, font=self.FONT_MAIN, bg="#3D3D3D", fg=self.TXT_COLOR, 
                        insertbackground=self.TXT_COLOR, relief="flat", bd=5)

    def _criar_label(self, parent, text, font=None, fg=None):
        """Cria um rótulo estilizado."""
        return tk.Label(parent, text=text, font=font or self.FONT_MAIN, 
                        bg=self.CARD_BG, fg=fg or self.TXT_COLOR)

    # ==========================================
    # TELA 1: CADASTRO DO ANIMAL
    # ==========================================
    def _construir_tela_cadastro(self):
        f = self.tela_cadastro
        
        self._criar_label(f, "Cadastrar Novo Animal", font=self.FONT_TITLE).pack(pady=15)

        self._criar_label(f, "Número / ID do Animal:", fg=self.TXT_MUTED).pack(anchor="w", padx=20)
        self.cad_numero = self._criar_entry(f)
        self.cad_numero.pack(fill="x", padx=20, pady=5)

        self._criar_label(f, "Nome do Animal:", fg=self.TXT_MUTED).pack(anchor="w", padx=20)
        self.cad_nome = self._criar_entry(f)
        self.cad_nome.pack(fill="x", padx=20, pady=5)

        tk.Button(f, text="Salvar Cadastro", bg=self.ACCENT_GREEN, fg="white", activebackground="#1B5E20",
                  activeforeground="white", font=self.FONT_BOLD, relief="flat", bd=0, 
                  command=self.salvar_cadastro).pack(pady=20, fill="x", padx=20, ipady=5)

        self.lbl_msg_cad = self._criar_label(f, "", font=self.FONT_BOLD)
        self.lbl_msg_cad.pack(pady=10)

    def salvar_cadastro(self):
        num_str = self.cad_numero.get().strip()
        nome = self.cad_nome.get().strip()

        if not num_str or not nome:
            self.lbl_msg_cad.config(text="❌ Preencha o Número e o Nome!", fg="#FF5252")
            return

        try:
            num = int(num_str)
        except ValueError:
            self.lbl_msg_cad.config(text="❌ O número deve conter apenas dígitos!", fg="#FF5252")
            return

        if num in self.rebanho:
            self.lbl_msg_cad.config(text=f"❌ O animal Nº {num} já está cadastrado!", fg="#FF5252")
            return

        self.rebanho[num] = {"nome": nome, "historico": []}
        self.lbl_msg_cad.config(text=f"✅ Animal '{nome}' (Nº {num}) cadastrado com sucesso!", fg="#69F0AE")

        self.cad_numero.delete(0, tk.END)
        self.cad_nome.delete(0, tk.END)

    # ==========================================
    # TELA 2: ATUALIZAÇÃO DE STATUS
    # ==========================================
    def _construir_tela_atualizacao(self):
        f = self.tela_atualizacao

        self._criar_label(f, "Atualizar Status do Animal", font=self.FONT_TITLE).pack(pady=15)

        self._criar_label(f, "Número do Animal (ID):", fg=self.TXT_MUTED).pack(anchor="w", padx=20)
        self.atu_numero = self._criar_entry(f)
        self.atu_numero.pack(fill="x", padx=20, pady=5)

        self._criar_label(f, "Temperatura (°C):", fg=self.TXT_MUTED).pack(anchor="w", padx=20)
        self.atu_temp = self._criar_entry(f)
        self.atu_temp.pack(fill="x", padx=20, pady=5)

        self._criar_label(f, "Comportamento (ex: Normal, Prostrado):", fg=self.TXT_MUTED).pack(anchor="w", padx=20)
        self.atu_comp = self._criar_entry(f)
        self.atu_comp.pack(fill="x", padx=20, pady=5)

        tk.Button(f, text="Registrar Medição", bg=self.ACCENT_BLUE, fg="white", activebackground="#0D47A1",
                  activeforeground="white", font=self.FONT_BOLD, relief="flat", bd=0, 
                  command=self.salvar_atualizacao).pack(pady=20, fill="x", padx=20, ipady=5)

        self.lbl_msg_atu = self._criar_label(f, "", font=self.FONT_BOLD)
        self.lbl_msg_atu.pack(pady=10)

    def salvar_atualizacao(self):
        num_str = self.atu_numero.get().strip()
        temp_str = self.atu_temp.get().strip()

        if not num_str or not temp_str:
            self.lbl_msg_atu.config(text="❌ Informe o Número e a Temperatura!", fg="#FF5252")
            return

        try:
            num = int(num_str)
            temp = float(temp_str.replace(",", "."))
        except ValueError:
            self.lbl_msg_atu.config(text="❌ Digite valores numéricos válidos!", fg="#FF5252")
            return

        if num not in self.rebanho:
            self.lbl_msg_atu.config(text="❌ Animal não localizado no sistema!", fg="#FF5252")
            return

        comp = self.atu_comp.get().strip().capitalize() if self.atu_comp.get().strip() else "Normal"
        data_hora = datetime.now().strftime("%d/%m %H:%M")

        registro = {"data": data_hora, "temp": temp, "comp": comp}
        self.rebanho[num]["historico"].append(registro)

        temp_critica = temp < 37.5 or temp > 39.5
        comp_critico = comp in ["Prostrado", "Apatico", "Apático", "Agitado", "Isolado", "Sem comer"]

        if temp_critica or comp_critico:
            msg = f"⚠️ ALERTA CRÍTICO!\nAnimal: {self.rebanho[num]['nome']} (Nº {num})\nTemp: {temp}°C | Estado: {comp}"
            self.lbl_msg_atu.config(text=msg, fg="#FF5252")
            messagebox.showwarning("ALERTA CRÍTICO", msg)
        else:
            self.lbl_msg_atu.config(text=f"✅ Registro salvo para {self.rebanho[num]['nome']} (Normal).", fg="#69F0AE")

        self.atu_temp.delete(0, tk.END)
        self.atu_comp.delete(0, tk.END)

    # ==========================================
    # TELA 3: RELATÓRIO INDIVIDUAL (HISTÓRICO)
    # ==========================================
    def _construir_tela_relatorio_individual(self):
        f = self.tela_rel_individual

        self._criar_label(f, "Relatório Individual", font=self.FONT_TITLE).pack(pady=10)

        self._criar_label(f, "Informe o Número do Animal:", fg=self.TXT_MUTED).pack(anchor="w", padx=20)
        self.rel_numero = self._criar_entry(f)
        self.rel_numero.pack(fill="x", padx=20, pady=5)

        tk.Button(f, text="Buscar Histórico Completo", bg=self.ACCENT_PURPLE, fg="white", activebackground="#4A148C",
                  activeforeground="white", font=self.FONT_BOLD, relief="flat", bd=0, 
                  command=self.gerar_relatorio_individual).pack(pady=10, fill="x", padx=20, ipady=4)

        self.txt_rel_ind = tk.Text(f, height=12, font=self.FONT_CODE, bg="#1E1E1E", fg=self.TXT_COLOR, relief="flat", bd=5)
        self.txt_rel_ind.pack(fill="both", expand=True, padx=15, pady=10)

    def gerar_relatorio_individual(self):
        self.txt_rel_ind.delete("1.0", tk.END)
        num_str = self.rel_numero.get().strip()

        if not num_str:
            self.txt_rel_ind.insert(tk.END, "⚠️ Por favor, digite o número do animal.")
            return

        try:
            num = int(num_str)
        except ValueError:
            self.txt_rel_ind.insert(tk.END, "❌ O número do animal deve conter apenas dígitos!")
            return

        if num not in self.rebanho:
            self.txt_rel_ind.insert(tk.END, f"❌ Animal Nº {num} não cadastrado.")
            return

        animal = self.rebanho[num]
        historico = animal["historico"]

        rel = f"=== HISTÓRICO DE SAÚDE ===\n"
        rel += f"ID: {num} | Nome: {animal['nome']}\n"
        rel += f"Total de Registros: {len(historico)}\n"
        rel += f"---------------------------\n\n"

        if not historico:
            rel += "Nenhum registro de temperatura ou comportamento cadastrado ainda.\n"
        else:
            for i, reg in enumerate(historico, 1):
                temp = reg['temp']
                comp = reg['comp']
                critico = (temp < 37.5 or temp > 39.5) or (comp in ["Prostrado", "Apatico", "Apático", "Agitado", "Isolado", "Sem comer"])
                status = "CRÍTICO ⚠️" if critico else "Normal OK"

                rel += f"#{i} [{reg['data']}]\n"
                rel += f"  Temp: {temp:.1f}°C | Estado: {comp}\n"
                rel += f"  Status: {status}\n"
                rel += f"---------------------------\n"

        self.txt_rel_ind.insert(tk.END, rel)

    # ==========================================
    # TELA 4: RELATÓRIO GERAL (TODOS OS ANIMAIS)
    # ==========================================
    def _construir_tela_relatorio_geral(self):
        f = self.tela_rel_geral

        self._criar_label(f, "Visão Geral do Rebanho", font=self.FONT_TITLE).pack(pady=10)

        tk.Button(f, text="🔄 Atualizar Painel Geral", bg=self.ACCENT_ORANGE, fg="white", activebackground="#E65100",
                  activeforeground="white", font=self.FONT_BOLD, relief="flat", bd=0, 
                  command=self.gerar_relatorio_geral).pack(pady=5, fill="x", padx=20, ipady=4)

        self.txt_rel_geral = tk.Text(f, height=12, font=self.FONT_CODE, bg="#1E1E1E", fg=self.TXT_COLOR, relief="flat", bd=5)
        self.txt_rel_geral.pack(fill="both", expand=True, padx=15, pady=10)

    def gerar_relatorio_geral(self):
        self.txt_rel_geral.delete("1.0", tk.END)

        if not self.rebanho:
            self.txt_rel_geral.insert(tk.END, "Nenhum animal cadastrado no rebanho.")
            return

        total_animais = len(self.rebanho)
        criticos = 0

        rel = f"=== PAINEL DE MONITORAMENTO ===\n"
        rel += f"Total do Rebanho: {total_animais} animal(is)\n"
        rel += f"-------------------------------\n\n"

        for num, animal in self.rebanho.items():
            historico = animal["historico"]
            
            if historico:
                ultimo = historico[-1]
                temp = ultimo['temp']
                comp = ultimo['comp']
                data = ultimo['data']
                
                is_critico = (temp < 37.5 or temp > 39.5) or (comp in ["Prostrado", "Apatico", "Apático", "Agitado", "Isolado", "Sem comer"])
                
                if is_critico:
                    criticos += 1
                    status_str = "⚠️ CRÍTICO"
                else:
                    status_str = "✅ Normal"

                rel += f"Nº {num} - {animal['nome']}\n"
                rel += f" Status : {status_str}\n"
                rel += f" Última : {temp:.1f}°C ({comp}) em {data}\n"
            else:
                rel += f"Nº {num} - {animal['nome']}\n"
                rel += f" Status : Sem dados registrados\n"

            rel += f"-------------------------------\n"

        header_resumo = f"ALERTAS CRÍTICOS: {criticos} de {total_animais} animais\n\n"
        self.txt_rel_geral.insert("1.0", header_resumo)
        self.txt_rel_geral.insert("3.0", rel)


if _name_ == "_main_":
    root = tk.Tk()
    app = AppRebanho(root)
    root.mainloop()
