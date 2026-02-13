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
public class Barco implements Veiculo {
    private String nome;
    private String capitao;
    
    public Barco(String nome){
        this.nome = nome;
    }
    
    public void setCapitao(String nome){
        this.capitao = nome;
    }
    
    public String getNome(){
        return nome;
    }

    @Override
    public String obterDescricao() {
        return "Barco -> Nome: " + nome;
    }
    
}
