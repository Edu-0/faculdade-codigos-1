package exercicios1;

import exercicios1.animais.Cachorro;
import exercicios1.animais.Cavalo;
import exercicios1.animais.Preguica;
import exercicios1.bases.Animal;
import exercicios1.veterinario.Veterinario;

public class Exercicios1 {
    public static void main(String[] args) {
        Animal cachorro = new Cachorro();
        Animal cavalo = new Cavalo();
        Animal preguica = new Preguica();
        
        cachorro.emitirSom();
        cavalo.emitirSom();
        preguica.emitirSom();
        
        Veterinario vet = new Veterinario();
        
        vet.examinar(cachorro);
        vet.examinar(cavalo);
        vet.examinar(preguica);
        
    }
    
}
