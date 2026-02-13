package veiculos;

/**
 *
 * @author 8288917
 */
public class Galpao {
    
    Veiculo[] veiculos = new Veiculo[999];
    
    public Galpao(){
        
    }
    
    public void adicionarVeiculo(Veiculo veiculo){
        for(int i = 0; i < veiculos.length; i++){
            if(veiculos[i] == null){
                veiculos[i] = veiculo;
                break;
            }
        }
    }
    
    public String imprimirRelacaoVeiculos(){
        String listaVeiculos = "";
        for(Veiculo veiculo:veiculos){
            if(veiculo != null){
                listaVeiculos += veiculo.obterDescricao() + "\n";
            }
        }
        System.out.println(listaVeiculos);
        return listaVeiculos;
    }
    
}
