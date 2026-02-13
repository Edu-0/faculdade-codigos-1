package br.univali.cc.prog3.banco;

/**
 *
 * @author Eduardo José de Souza
 */
public class Banco {
    private String nome;
    private int numero;

    private ContaCorrente[] contas = new ContaCorrente[999];

    private int indice = 0;

    public void criarConta(double saldoInicial){
        numero = indice;
        this.contas[indice++] = new ContaCorrente(numero, saldoInicial);
    }

    public void criarConta(double saldoInicial, double limite){
        numero = indice;
        this.contas[indice++] = new ContaCorrente(numero, saldoInicial, limite);
    }

    public void depositar(int conta, double valor){
        if(localizarConta(conta) == null) return;
        contas[conta].depositar(valor);
    }

    public String emitirExtrato(int conta){
        if(localizarConta(conta) == null) return null;
        return contas[conta].emitirExtrato();
    }

    private ContaCorrente localizarConta(int conta){
        for(int i = 0; i< indice; i++){
            if(contas[i].getNumeroConta() == conta){
                return contas[i];
            }
        }
        return null;
    }

    public void sacar(int conta, double valor){
        if(localizarConta(conta) == null) return;
        if(valor > contas[conta].getSaldo()) return;
        if(valor > contas[conta].getLimite()) return;
        contas[conta].sacar(valor);
    }

    public void transferir(int contaOrigem, int contaDestino, double valor){
        if(localizarConta(contaOrigem) == null || localizarConta(contaDestino) == null) return;
        contas[contaOrigem].sacar(valor);
        contas[contaDestino].depositar(valor);
    }

}

