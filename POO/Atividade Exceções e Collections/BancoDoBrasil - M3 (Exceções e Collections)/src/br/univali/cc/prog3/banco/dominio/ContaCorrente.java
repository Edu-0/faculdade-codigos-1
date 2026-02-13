/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package br.univali.cc.prog3.banco.dominio;

import br.univali.cc.prog3.banco.exceptions.LimiteNegativoException;
import br.univali.cc.prog3.banco.exceptions.MovimentacaoNegativaException;
import br.univali.cc.prog3.banco.exceptions.SaldoInsuficienteException;
import java.util.LinkedList;
import java.util.List;

/**
 *
 * @author 1978233
 */
public class ContaCorrente {
    private boolean especial;
    private double limite;
    private int numero;
    private double saldo;
    private List <Movimentacao> movimentacoes = new LinkedList<>();

    public ContaCorrente(int numero, double saldoInicial) throws MovimentacaoNegativaException {
        if(saldoInicial < 0){
            throw new MovimentacaoNegativaException();
        }
        this.especial = false;
        this.limite = 0;
        this.numero = numero;
        this.saldo = saldoInicial;
        this.criarMovimentacao("Saldo inicial", 'C', saldoInicial);
    }

    public ContaCorrente(int numero, double saldoInicial, double limite) throws MovimentacaoNegativaException, LimiteNegativoException {
        if(saldoInicial < 0){
            throw new MovimentacaoNegativaException();
        }
        if(limite < 0){
            throw new LimiteNegativoException();
        }
        this.especial = true;
        this.limite = limite;
        this.numero = numero;
        this.saldo = saldoInicial;
        this.criarMovimentacao("Saldo inicial", 'C', saldoInicial);
    }
    
    public int getNumeroConta() {
        return this.numero;
    }
    
    protected boolean depositar(double valor) throws MovimentacaoNegativaException{
        if (valor > 0) {
            this.saldo+=valor;
            this.criarMovimentacao("Depósito", 'C', valor);
            return true;
        }
        throw new MovimentacaoNegativaException();
    }
    
    protected boolean sacar(double valor) throws SaldoInsuficienteException, MovimentacaoNegativaException {
        if(valor < 0){
            throw new MovimentacaoNegativaException();
        }
        if (this.saldo+this.limite >= valor) {
            this.saldo -= valor;
            this.criarMovimentacao("Saque", 'D', valor);
            return true;
        }
        throw new SaldoInsuficienteException();
    }
    
    private void criarMovimentacao(String descricao, char tipo, double valor) {
        movimentacoes.add(new Movimentacao(descricao, tipo, valor));
    }
    
    protected String emitirExtrato() {
        String extrato = "Extrato bancário C/C "+numero;
        for(Movimentacao movimentacao:movimentacoes){
            extrato += "\n"+movimentacao.getMovimentacao();
        }
        extrato += "\n Saldo final R$ "+this.saldo;
        if (especial) {
            extrato += "\n Limite R$ "+this.limite;
        }
        return extrato;
    }
}
