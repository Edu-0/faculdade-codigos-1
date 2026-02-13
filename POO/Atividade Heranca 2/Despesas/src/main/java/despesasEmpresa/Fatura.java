package despesasEmpresa;

public class Fatura implements Despesa {

    private double valorDaFatura;
    
    public Fatura(double valorDaFatura){
        this.valorDaFatura = valorDaFatura;
    }
    
    @Override
    public double getDespesa() {
        return valorDaFatura;
    }
    
}
