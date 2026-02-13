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
public class Helicoptero implements Veiculo {
    private String modelo;
    private String sigla;
    private String piloto;
    
    public Helicoptero(String modelo, String sigla){
        this.modelo = modelo;
        this.sigla = sigla;
    }
    
    public void setPiloto(String nome){
        this.piloto = piloto;
    }

    @Override
    public String obterDescricao() {
        return "Helicoptero -> Modelo: " + modelo + " | Sigla: " + sigla;
    }
    
}
