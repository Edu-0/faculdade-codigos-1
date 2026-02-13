package interfacevisual;

import java.util.Scanner;
import veiculos.Barco;
import veiculos.Caminhao;
import veiculos.Carro;
import veiculos.Galpao;
import veiculos.Helicoptero;

/**
 *
 * @author 8288917
 */
public class InterfaceGalpao {
    public void iniciarPrograma(){
        Galpao galpaoBruce = new Galpao();
    
        Scanner sc = new Scanner(System.in);

        int opcao;
        int opcaoVeiculos;
        
        /* Carro e Caminhao */
        
        double potencia, capacidadeCarga;
        String modelo, placa;
        
        /* Barco e Helicoptero */
        
        String nomeBarco;
        String modeloHelicoptero;
        String siglaHelicoptero;
        
        do{
            System.out.println("Selecione uma opcao: ");
            System.out.println("\n1 - Adicionar veiculo\n2 - Imprimir a relação dos veículos\n3 - Sair\n");
            
            opcao = sc.nextInt();
            
            switch(opcao){
                case 1:
                    System.out.println("\nSelecione o tipo de veiculo a ser adicionado: ");
                    System.out.println("\n1 - Carro\n2 - Caminhao\n3 - Helicoptero\n4 - Barco\n");
                    opcaoVeiculos = sc.nextInt();
                    
                    switch(opcaoVeiculos){
                        case 1:
                            System.out.println("Insira o modelo do carro: ");
                            modelo = sc.next();
                            
                            System.out.println("Insira a placa do carro: ");
                            placa = sc.next();
                            
                            System.out.println("Insira a potencia do carro: ");
                            potencia = sc.nextInt();
                            
                            galpaoBruce.adicionarVeiculo(new Carro(potencia, modelo, placa));
                            
                            break; 
                        case 2:
                            System.out.println("Insira o modelo do caminhao: ");
                            modelo = sc.next();
                            
                            System.out.println("Insira a placa do caminhao: ");
                            placa = sc.next();

                            System.out.println("Insira a capacidade de carga do caminhao: ");
                            capacidadeCarga = sc.nextInt();
                            
                            galpaoBruce.adicionarVeiculo(new Caminhao(capacidadeCarga, modelo, placa));
                            
                            break;
                        case 3:
                            System.out.println("Insira o modelo do helicoptero: ");
                            modeloHelicoptero = sc.next();

                            System.out.println("Insira a sigla do helicoptero: ");
                            siglaHelicoptero = sc.next();
                            
                            galpaoBruce.adicionarVeiculo(new Helicoptero(modeloHelicoptero, siglaHelicoptero));
                            
                            break;
                        case 4:
                            System.out.println("Insira o nome do barco: ");
                            nomeBarco = sc.next();
                            
                            galpaoBruce.adicionarVeiculo(new Barco(nomeBarco));
                            
                            break;
                        default:
                            System.out.println("Nenhuma opcao valida selecionada!");
                    }
                    break;
                case 2:
                    System.out.println(galpaoBruce.imprimirRelacaoVeiculos());
                    break;
                case 3:
                    System.out.println("Saindo do galpao!");
                    break;
                default:
                    System.out.println("Opcao invalida");
            }
        }while(opcao != 3);
    }
}
