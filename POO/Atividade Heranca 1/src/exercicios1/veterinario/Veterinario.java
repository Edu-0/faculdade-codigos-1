/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package exercicios1.veterinario;

import exercicios1.bases.Animal;

/**
 *
 * @author 8288917
 */
public class Veterinario implements Trabalho {
    
    Animal animal = new Animal();

    @Override
    public void examinar() {
        animal.emitirSom();
    }

    public void examinar(Animal cavalo) {
    
    }

    
    
}
