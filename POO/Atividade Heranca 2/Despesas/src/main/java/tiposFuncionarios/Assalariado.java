package tiposFuncionarios;

import despesasEmpresa.Despesa;
import despesasEmpresa.Funcionario;

public class Assalariado extends Funcionario implements Despesa {
    
    private double salario;
    
    @Override
    public double calcularSalario() {
        return salario;
    }
    
    public Assalariado(double salario){
        this.salario = salario;
    }    

    @Override
    public double getDespesa() {
        return this.salario;
    }
    
}
