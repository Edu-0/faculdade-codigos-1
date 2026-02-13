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
public abstract class VeiculoTerrestre {
    
    protected String modelo;
    protected String placa;
    protected String motorista;
    
    public VeiculoTerrestre(String modelo, String placa){
        this.modelo = modelo;
        this.placa = placa;
    }
    
    public void setMotorista(String nome){
        this.motorista = nome;
    }
    
    public String getPlaca(){
        return placa;
    }
    
    public String detalhar(){
        return "Modelo: " + modelo + " | Placa: " + placa;
    }
    
}
