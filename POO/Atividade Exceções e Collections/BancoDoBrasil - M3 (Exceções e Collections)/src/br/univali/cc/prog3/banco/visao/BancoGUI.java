package br.univali.cc.prog3.banco.visao;

import br.univali.cc.prog3.banco.dominio.Banco;
import br.univali.cc.prog3.banco.exceptions.ContasMesmoNumException;
import br.univali.cc.prog3.banco.exceptions.LimiteNegativoException;
import br.univali.cc.prog3.banco.exceptions.MovimentacaoNegativaException;
import br.univali.cc.prog3.banco.exceptions.SaldoInsuficienteException;
import br.univali.cc.prog3.banco.exceptions.TransacaoContaInvalidaException;
import java.util.Scanner;

/**
 *
 * @author 1978233
 */
public class BancoGUI {
    private Banco banco;
    
    public String lerValor(String rotulo) {
        System.out.print(rotulo+": ");
        Scanner leitor = new Scanner(System.in);
        return leitor.nextLine();
    }

    public BancoGUI(Banco banco) {
        this.banco = banco;
    }
    
    public void menu() {
        char opcao;
        do {
            System.out.println("Menu do "+this.banco.getNome());
            System.out.println("1 - Criar conta simples");
            System.out.println("2 - Criar conta especial");
            System.out.println("3 - Depositar");
            System.out.println("4 - Sacar");
            System.out.println("5 - Transferir");
            System.out.println("6 - Extrato");
            opcao = this.lerValor("Selecione uma opção").toUpperCase().charAt(0);
            switch (opcao) {
                case '1': criarContaSimples();break;
                case '2': criarContaEspecial();break;
                case '3': depositar();break;
                case '4': sacar();break;
                case '5': transferir();break;
                case '6': extrato();break;
            }
        } while (opcao != 'S');
    }

    private void criarContaSimples() {
        double saldoInicial = Double.parseDouble(lerValor("Informe o saldo inicial"));
        try{
            this.banco.criarConta(saldoInicial);
        }catch(MovimentacaoNegativaException ex){
            System.out.println("Erro: Saldo inicial negativo!");
        }catch(ContasMesmoNumException ex){
            System.out.println("Erro: Conta com numero ja existente!");
        }
    }
    
    private void criarContaEspecial() {
        double saldoInicial = Double.parseDouble(lerValor("Informe o saldo inicial"));
        double limite = Double.parseDouble(lerValor("Informe o limite da conta"));
        try{
            this.banco.criarConta(saldoInicial, limite);
        }catch(MovimentacaoNegativaException ex){
            System.out.println("Erro: Saldo inicial negativo!");
        }catch(ContasMesmoNumException ex){
            System.out.println("Erro: Conta com numero ja existente!");
        }catch(LimiteNegativoException ex){
            System.out.println("Erro: Limite negativo inserido!");
        }
    }
    
    private void depositar() {
        int numero = Integer.parseInt(lerValor("Informe o numero da conta"));
        double valor = Double.parseDouble(lerValor("Informe o valor para depósito"));
        try{
            this.banco.depositar(numero, valor);
        }catch(MovimentacaoNegativaException ex){
            System.out.println("Erro: Valor de deposito negativo!");
        }catch(TransacaoContaInvalidaException ex){
            System.out.println("Erro: Numero de conta invalido!");
        }
        
    }
    
    private void sacar() {
        int numero = Integer.parseInt(lerValor("Informe o numero da conta"));
        double valor = Double.parseDouble(lerValor("Informe o valor para saque"));
        try{
            this.banco.sacar(numero, valor);
        }catch(SaldoInsuficienteException ex){
            System.out.println("Erro: Saldo para transacao invalido!");
        }catch(MovimentacaoNegativaException ex){
            System.out.println("Erro: Valor de saque negativo!");
        }catch(TransacaoContaInvalidaException ex){
            System.out.println("Erro: Numero de conta invalido!");
        }
        
    }    
    
    private void transferir() {
        int numeroOrigem = Integer.parseInt(lerValor("Informe o numero da conta de origem"));
        int numeroDestino = Integer.parseInt(lerValor("Informe o numero da conta de destino"));
        double valor = Double.parseDouble(lerValor("Informe o valor para transferência"));
        try{
            this.banco.transferir(numeroOrigem, numeroDestino, valor);
        }catch(SaldoInsuficienteException ex){
            System.out.println("Erro: Saldo insuficiente para saque!");
        }catch(MovimentacaoNegativaException ex){
            System.out.println("Erro: Valor para saque negativo!");
        }catch(TransacaoContaInvalidaException ex){
            System.out.println("Erro: Conta para transacao invalida!");
        }
        
    }    
    
    private void extrato(){
        int numero = Integer.parseInt(lerValor("Informe o numero da conta"));
        try{
            System.out.println(this.banco.emitirExtrato(numero));
        }catch(TransacaoContaInvalidaException ex){
            System.out.println("Erro: Conta para impressao de extrato invalida!");
        }
    }
}
