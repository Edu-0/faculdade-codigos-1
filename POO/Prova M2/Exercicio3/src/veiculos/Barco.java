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
