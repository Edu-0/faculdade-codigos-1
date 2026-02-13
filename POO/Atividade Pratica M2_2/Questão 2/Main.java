package gastos;

import java.util.Date;
import java.util.Scanner;

/**
 *
 * @author Eduardo José de Souza
 */
public class Main {
    public static void main(String[] args) {
        Aplicacao app = new Aplicacao();

        Scanner sc = new Scanner(System.in);

        // Criando as Formas de Pagamento (Exemplos)
        FormaPagamento credito = new FormaPagamento();
        credito.setDescricao("Crédito");
        app.AdicionarFormaPagamento(credito);

        FormaPagamento debito = new FormaPagamento();
        debito.setDescricao("Débito");
        app.AdicionarFormaPagamento(debito);

        FormaPagamento dinheiro = new FormaPagamento();
        dinheiro.setDescricao("Dinheiro");
        app.AdicionarFormaPagamento(dinheiro);

        FormaPagamento pix = new FormaPagamento();
        pix.setDescricao("PIX");
        app.AdicionarFormaPagamento(pix);

        // Criando os Tipos de Gastos (Exemplos)
        TipoGasto refeicao = new TipoGasto();
        refeicao.setDescricao("Refeição");
        app.AdicionarTipoGasto(refeicao);

        TipoGasto roupa = new TipoGasto();
        roupa.setDescricao("Roupa");
        app.AdicionarTipoGasto(roupa);

        TipoGasto remedio = new TipoGasto();
        remedio.setDescricao("Remédio");
        app.AdicionarTipoGasto(remedio);

        TipoGasto transporte = new TipoGasto();
        transporte.setDescricao("Transporte");
        app.AdicionarTipoGasto(transporte);

        TipoGasto lazer = new TipoGasto();
        lazer.setDescricao("Lazer");
        app.AdicionarTipoGasto(lazer);

        TipoGasto essenciais = new TipoGasto();
        essenciais.setDescricao("Essenciais");
        app.AdicionarTipoGasto(essenciais);

        while (true) {
            int opcao;

            String descricao;
            double valor;
            int ano = 0;
            int mes = 0;
            int dia = 0;

            int tipoGasto;
            int formaPagamento;

            System.out.println("Escolha uma opção: ");
            System.out.println("0 - Cadastrar gasto | 1 - Listar gastos | 2 - Sair");
            opcao = sc.nextInt();
            sc.nextLine();

            switch (opcao) {
                case 0:
                    System.out.println("Descrição/Nome da Compra: ");
                    descricao = sc.nextLine();

                    System.out.println("Valor da Compra: ");
                    valor = sc.nextDouble();

                    while (ano < 1900) {
                        System.out.println("Ano: ");
                        ano = sc.nextInt();
                    }
                    while (mes < 1 || mes > 12) {
                        System.out.println("Mes: ");
                        mes = sc.nextInt();
                    }
                    while (dia > 31 || dia < 1) {
                        System.out.println("Dia: ");
                        dia = sc.nextInt();
                    }

                    Date data = new Date(ano - 1900, mes - 1, dia);

                    do {
                        System.out.println("Tipo de Gasto: ");
                        System.out.println("0 - Refeição | 1 - Roupa | 2 - Remédio | 3 - Transporte | 4 - Lazer | 5 - Essenciais");
                        tipoGasto = sc.nextInt();
                    } while (tipoGasto < 0 || tipoGasto >= app.indiceTipos);
                    do {
                        System.out.println("Forma de Pagamento: ");
                        System.out.println("0 - Crédito | 1 - Débito | 2 - Dinheiro | 3 - PIX");
                        formaPagamento = sc.nextInt();
                    } while (formaPagamento < 0 || formaPagamento >= app.indiceFormas);

                    sc.nextLine();

                    app.novoGasto(descricao, data, valor, app.tipos[tipoGasto], app.formas[formaPagamento]);

                    break;
                case 1:
                    while(mes < 1 || mes > 12 || ano < 1900) {
                        System.out.println("Digite o ano de consulta: ");
                        ano = sc.nextInt();
                        System.out.println("Digite o mês de consulta (1-12): ");
                        mes = sc.nextInt();
                        if(mes < 1 || mes > 12){
                            System.out.println("Mês inválido. Digite a data novamente: ");
                        }else if(ano < 1900){
                            System.out.println("Ano menor que 1900. Digite a data novamente: ");
                        }
                    }
                    app.listarGastos(mes - 1, ano - 1900);
                    break;
                case 2:
                    System.exit(0);
                    break;
                default:
                    System.out.println("Nenhuma opção válida selecionada");
            }
        }
    }
}