/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package veiculos;

/**
 *
 * @author 8288917
 */
public class Carro extends VeiculoTerrestre implements Veiculo {
    private double potencia;
    
    public Carro(double potencia, String modelo, String placa){
        super(modelo, placa);
        this.potencia = potencia;
    }
    
    public double getPotencia(){
        return potencia;
    }

    @Override
    public String obterDescricao() {
        return "Carro -> Modelo: " + modelo + " | Potencia: " + potencia + " | Placa: " + placa;
    }
}
