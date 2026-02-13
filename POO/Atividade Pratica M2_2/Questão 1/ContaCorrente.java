package br.univali.cc.prog3.banco;

/**
 *
 * @author Eduardo José de Souza
 */
public class ContaCorrente {
    private boolean especial;
    private double limite;
    private int numero;
    private double saldo;

    Movimentacao[] movimentacoes = new Movimentacao[100];

    private int indice = 0;

    public ContaCorrente(int numero, double saldoInicial) {
        this.numero = numero;
        this.saldo = saldoInicial;
        this.limite = saldo;
    }

    public ContaCorrente(int numero, double saldoInicial, double limite) {
        this.numero = numero;
        this.saldo = saldoInicial;
        this.limite = limite;
    }

    private void criarMovimentacao(String descricao, char tipo, double valor) {
        this.movimentacoes[indice++] = new Movimentacao(descricao, tipo, valor);
    }

    protected boolean depositar(double valor) {
        if(valor <= 0) return false;
        criarMovimentacao("Depósito", 'D', valor);
        saldo += valor;
        return true;
    }

    protected String emitirExtrato(){
        String extrato = "";

        for(int i = 0; i < indice; i++){
            extrato += movimentacoes[i].getMovimentacao() + "\n";
        }

        return extrato;
    }

    public int getNumeroConta(){
        return numero;
    }

    public double getSaldo(){
        return saldo;
    }
    
    public double getLimite(){
        return limite;
    }

    protected boolean sacar(double valor) {
        if (valor <= 0) return false;
        if (valor > limite) return false;
        if (valor > saldo) return false;
        criarMovimentacao("Saque", 'S', valor);
        saldo -= valor;
        return true;
    }

}
