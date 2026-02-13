/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package exercicios1.animais;

import exercicios1.bases.AcaoTerrestre;
import exercicios1.bases.Animal;
import exercicios1.bases.AnimalInterface;

/**
 *
 * @author 8288917
 */
public class Cachorro extends Animal implements AnimalInterface, AcaoTerrestre{
    
    private int idade;
    private String nome;
    
    void Cachorro(int idade, String nome){
        this.idade = idade;
        this.nome = nome;
    }    
    
    @Override
    public void emitirSom() {
        System.out.println("Au au au");
    }

    @Override
    public void correr() {
        System.out.println("Correndo rapidamente");
    }
    
}
