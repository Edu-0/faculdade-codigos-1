package tiposFuncionarios;

import despesasEmpresa.Despesa;
import despesasEmpresa.Funcionario;

public class Comissionado extends Funcionario implements Despesa {

    private double salarioBase;
    private double comissao;
    
    private double salario;
    
    @Override
    public double calcularSalario() {
        return salarioBase + comissao;
    }
    
    public Comissionado(double comissao, double salarioBase){
        this.comissao = comissao;
        this.salarioBase = salarioBase;
        
        salario = calcularSalario();
    }

    @Override
    public double getDespesa() {
        return this.salario;
    }
    
}
