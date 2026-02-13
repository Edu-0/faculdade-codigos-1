package veiculos;

/**
 *
 * @author 8288917
 */
public class Caminhao extends VeiculoTerrestre implements Veiculo{
    private double capacidadeCarga;

    public Caminhao(double capacidade, String modelo, String placa) {
        super(modelo, placa);
        this.capacidadeCarga = capacidade;
    }
    
    public double getCapacidadeCarga(){
        return capacidadeCarga;
    }

    @Override
    public String obterDescricao() {
        return "Caminhao -> Modelo: " + modelo + " | Capacidade de Carga: " + capacidadeCarga + " kg | Placa: " + placa;
    }
}
