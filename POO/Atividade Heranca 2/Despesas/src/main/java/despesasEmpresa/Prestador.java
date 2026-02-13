package despesasEmpresa;

public class Prestador implements Despesa {

    private double valorServico;
    
    public Prestador(double valorServico){
        this.valorServico = valorServico;
    }
    
    @Override
    public double getDespesa() {
        return valorServico;
    }
    
}
