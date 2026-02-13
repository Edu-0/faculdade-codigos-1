package despesasEmpresa;

public class Empresa {    
    private Despesa[] despesas = new Despesa[999];
    
    public void adicionarFuncionario(Funcionario funcionario){
        for(int i = 0; i < despesas.length; i++){
            if(despesas[i] == null){
                despesas[i] = funcionario;
                break;
            }
        }
    }
    
    public void adicionarFatura(Fatura fatura){
        for(int i = 0; i < despesas.length; i++){
            if(despesas[i] == null){
                despesas[i] = fatura;
                break;
            }
        }
    }
    
    public void adicionarPrestador(Prestador prestador){
        for(int i = 0; i < despesas.length; i++){
            if(despesas[i] == null){
                despesas[i] = prestador;
                break;
            }
        }
    }
    
    public double somarDespesas(){
        double soma = 0;
        
        for(Despesa despesa:despesas){
            if(despesa != null)
                soma += despesa.getDespesa();
        }
        
        return soma;
    }
    
}
