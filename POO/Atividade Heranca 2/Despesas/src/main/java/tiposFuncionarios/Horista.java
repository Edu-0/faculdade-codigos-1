package tiposFuncionarios;

import despesasEmpresa.Despesa;
import despesasEmpresa.Funcionario;

public class Horista extends Funcionario implements Despesa {
    
    private int horasTrabalhadas;
    private double salarioPorHora;
    
    private double salario;
    
    public double calcularSalario() {
        return salarioPorHora * this.horasTrabalhadas;
    }
    
    public Horista(int horasTrabalhadas, double salarioPorHora){
        this.horasTrabalhadas = horasTrabalhadas;
        this.salarioPorHora = salarioPorHora;
        
        this.salario = calcularSalario();
    }

    @Override
    public double getDespesa() {
        return this.salario;
    }
    
}
