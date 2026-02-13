/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package exercicios1.animais;

import exercicios1.bases.AcaoArboricolas;
import exercicios1.bases.Animal;
import exercicios1.bases.AnimalInterface;

/**
 *
 * @author 8288917
 */
public class Preguica extends Animal implements AnimalInterface, AcaoArboricolas{
    
    private int idade;
    private String nome;
    
    void Preguica(int idade, String nome){
        this.idade = idade;
        this.nome = nome;
    }    
    
    @Override
    public void emitirSom() {
        System.out.println("Sons de bocejo");
    }

    @Override
    public void subirArvore() {
        System.out.println("Subindo a árvore lentamente...");
    }
    
}
