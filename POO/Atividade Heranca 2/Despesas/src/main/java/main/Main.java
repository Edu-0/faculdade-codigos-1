package main;

import tiposFuncionarios.Assalariado;
import tiposFuncionarios.Comissionado;
import tiposFuncionarios.Horista;
import despesasEmpresa.Empresa;
import despesasEmpresa.Fatura;
import despesasEmpresa.Prestador;
import java.util.Scanner;

public class Main {

    public static void main(String[] args) {
        Empresa empresa = new Empresa();
        
        Scanner sc = new Scanner(System.in);
        
        int opcao = 0;
        int funcionario = 0;
        
        /*Assalariado*/
        double salario;
        
        /*Horista*/
        double salarioPorHora;
        int horasTrabalhadas;
        
        /*Comissionado*/
        double salarioBase;
        double comissao;
        
        /*Gasto com uma fatura*/
        double valorDaFatura;
        
        /*Gasto com um prestador*/
        double valorServico;
        
        do{
            
            System.out.println("Escolha uma opcao a seguir: ");

            System.out.println("1 - Adicionar Funcionario");
            System.out.println("2 - Adicionar Fatura");
            System.out.println("3 - Adicionar Valor Prestador");
            System.out.println("4 - Somar Despesas");
            System.out.println("5 - Sair");

            opcao = sc.nextInt();
        
        
            switch(opcao){
                case 1:
                    System.out.println("Qual o modo de trabalho do funcionario?");
                    System.out.println("1 - Assalariado");
                    System.out.println("2 - Horista");
                    System.out.println("3 - Comissionado");
                    
                    funcionario = sc.nextInt();
                    
                    switch(funcionario){
                        
                        case 1:
                            System.out.println("");
                            
                            System.out.println("Insira o salario: ");
                            salario = sc.nextDouble();
                            if(salario > 0)
                                empresa.adicionarFuncionario(new Assalariado(salario));
                            else
                                System.out.println("Salario invalido!");
                            
                            break;
                        case 2:
                            System.out.println("");
                            
                            System.out.println("Insira o valor por hora: ");
                            salarioPorHora = sc.nextDouble();
                            
                            System.out.println("Insira as horas trabalhadas: ");
                            horasTrabalhadas = sc.nextInt();
                            
                            if(salarioPorHora > 0 && horasTrabalhadas > 0)
                                empresa.adicionarFuncionario(new Horista(horasTrabalhadas, salarioPorHora));
                            else
                                System.out.println("Salario invalido!");
                            
                            break;
                        case 3:
                            System.out.println("");
                            
                            System.out.println("Insira o salario base: ");
                            salarioBase = sc.nextDouble();
                            
                            System.out.println("Insira quanto foi ganho de comissao: ");
                            comissao = sc.nextDouble();
                            
                            if(salarioBase > 0 && comissao > 0)
                                empresa.adicionarFuncionario(new Comissionado(comissao, salarioBase));
                            else
                                System.out.println("Salario invalido!");
                            
                            break;
                        default:
                            System.out.println("Opcao invalida, tente novamente!\n");
                    }
                    break;
                case 2:
                    System.out.println("Insira o valor da fatura: ");
                    valorDaFatura = sc.nextDouble();
                    
                    if(valorDaFatura > 0)
                        empresa.adicionarFatura(new Fatura(valorDaFatura));
                    else
                        System.out.println("Valor invalido!");
                    
                    break;
                case 3:
                    System.out.println("Insira o valor de servico cobrado pelo prestador: ");
                    valorServico = sc.nextDouble();
                    
                    if(valorServico > 0)
                        empresa.adicionarPrestador(new Prestador(valorServico));
                    else
                            System.out.println("Valor de servico invalido!");
                    
                    break;
                case 4:
                    System.out.println(empresa.somarDespesas());
                    
                    break;
                case 5:
                    break;
                default:
                    System.out.println("Opcao invalida!");
            }
        }while(opcao != 5);
        
        sc.close();
    
    }
}
