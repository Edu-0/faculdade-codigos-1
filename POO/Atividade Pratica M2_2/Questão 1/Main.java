package br.univali.cc.prog3.banco;

import java.util.Scanner;

/**
 *
 * @author Eduardo José de Souza
 */
public class Main {
    public static void main(String[] args) {

        Banco banco = new Banco();

        Scanner sc = new Scanner(System.in);

        System.out.println("Bem vindo ao Banco!");
        System.out.println("=====================");

        banco.criarConta(1000);
        banco.criarConta(2000);
        banco.criarConta(3000);

        while (true) {
            double valor;
            int conta;

            int opcao = -1;
            System.out.println("Escolha uma opção: ");
            System.out.println("1 - Criar conta\n2 - Depositar\n3 - Sacar\n4 - Transferir\n5 - Emitir extrato\n6 - Sair");
            opcao = sc.nextInt();
            switch (opcao) {
                case 1: // Criar conta
                    System.out.println("Valor inicial: ");
                    double valorInicial = sc.nextDouble();

                    sc.nextLine();

                    System.out.println("A conta tem limite? (S/N) ");
                    String resposta = sc.next();

                    if (resposta.equals("S") || resposta.equals("s")) {
                        System.out.println("Limite: ");
                        double limite = sc.nextDouble();
                        banco.criarConta(valorInicial, limite);
                    }else{
                        banco.criarConta(valorInicial);
                    }

                    break;
                case 2: // Depositar
                    System.out.println("Valor: ");
                    valor = sc.nextDouble();

                    System.out.println("Conta: ");
                    conta = sc.nextInt();

                    banco.depositar(conta, valor);

                    break;
                case 3: // Sacar
                    System.out.println("Valor: ");
                    valor = sc.nextDouble();

                    System.out.println("Conta: ");
                    conta = sc.nextInt();

                    banco.sacar(conta, valor);

                    break;
                case 4: // Transferir
                    System.out.println("Conta origem: ");
                    int contaOrigem = sc.nextInt();

                    System.out.println("Conta destino: ");
                    int contaDestino = sc.nextInt();

                    System.out.println("Valor: ");
                    valor = sc.nextDouble();

                    banco.transferir(contaOrigem, contaDestino, valor);

                    break;
                case 5: // Extrato
                    System.out.println("Conta: ");
                    conta = sc.nextInt();

                    System.out.println(banco.emitirExtrato(conta));
                    break;
                case 6:
                    System.exit(0);
                    break;
                default:
                    System.out.println("Nenhuma opção válida selecionada!");
            }
        }


    }
}