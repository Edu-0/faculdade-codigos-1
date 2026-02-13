/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package br.univali.cc.prog3.banco.dominio;

import br.univali.cc.prog3.banco.exceptions.ContasMesmoNumException;
import br.univali.cc.prog3.banco.exceptions.LimiteNegativoException;
import br.univali.cc.prog3.banco.exceptions.MovimentacaoNegativaException;
import br.univali.cc.prog3.banco.exceptions.SaldoInsuficienteException;
import br.univali.cc.prog3.banco.exceptions.TransacaoContaInvalidaException;
import java.util.LinkedHashMap;
import java.util.Map;

/**
 *
 * @author 1978233
 */
public class Banco {
    private String nome;
    private int numero;
    private Map <Integer, ContaCorrente> contas;
    // private ContaCorrente[] contas;
    
    private int numeroConta = 0;
    
    public Banco(String nome, int numero) {
        this.nome = nome;
        this.numero = numero;
        this.contas = new LinkedHashMap();
    }
    
    public void criarConta(double saldoInicial) throws MovimentacaoNegativaException, ContasMesmoNumException {
        int novoNumero = this.numeroConta++;
        if(this.contas.containsKey(novoNumero)){
            numeroConta--;
            throw new ContasMesmoNumException();
        }
        contas.put(novoNumero, new ContaCorrente(novoNumero+1, saldoInicial));
    }

    public void criarConta(double saldoInicial, double limite) throws MovimentacaoNegativaException, LimiteNegativoException, ContasMesmoNumException {
        int novoNumero = this.numeroConta++;
        if(this.contas.containsKey(novoNumero)){
            numeroConta--;
            throw new ContasMesmoNumException();
        }
        contas.put(novoNumero, new ContaCorrente(novoNumero+1, saldoInicial, limite));
    }

    private ContaCorrente localizarConta(int numero) {
        return contas.get(numero); // Retorna a conta se existe, retorna null se não acha.
    }
    
    public void depositar(int numero, double valor) throws MovimentacaoNegativaException, TransacaoContaInvalidaException {
        ContaCorrente contaCorrente = this.localizarConta(numero);
        if (contaCorrente != null) {
            contaCorrente.depositar(valor);
            return;
        }
        throw new TransacaoContaInvalidaException();
    }
    
    public void sacar(int numero, double valor) throws SaldoInsuficienteException, MovimentacaoNegativaException, TransacaoContaInvalidaException {
        ContaCorrente contaCorrente = this.localizarConta(numero);
        if (contaCorrente != null) {
            contaCorrente.sacar(valor); 
            return;
        }
        throw new TransacaoContaInvalidaException();
    }
    
    public void transferir(int numeroOrigem, int numeroDestino, double valor) throws SaldoInsuficienteException, MovimentacaoNegativaException, TransacaoContaInvalidaException {
        ContaCorrente origem = this.localizarConta(numeroOrigem);
        ContaCorrente destino = this.localizarConta(numeroDestino);
        if (origem != null && destino != null) {
            if (origem.sacar(valor)) {
                destino.depositar(valor);
                return;
            }
        }
        throw new TransacaoContaInvalidaException();
    }
    
    public String emitirExtrato(int numero) throws TransacaoContaInvalidaException{
        ContaCorrente contaCorrente = this.localizarConta(numero);
        if (contaCorrente != null) {
            return contaCorrente.emitirExtrato();
        }
        throw new TransacaoContaInvalidaException();
    }

    public String getNome() {
        return nome;
    }
}
