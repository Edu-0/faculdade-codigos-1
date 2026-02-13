package gastos;

import java.util.Date;

/**
 *
 * @author eduar
 */
public class Aplicacao {
    private Gasto[] gastos = new Gasto[999];
    public FormaPagamento[] formas = new FormaPagamento[999];
    public TipoGasto[] tipos = new TipoGasto[999];

    public int indiceFormas = 0;
    public int indiceTipos = 0;
    private int indiceGastos = 0;

    public void AdicionarFormaPagamento(FormaPagamento forma) {
        this.formas[indiceFormas++] = forma;
    }

    public void AdicionarTipoGasto(TipoGasto tipo) {
        this.tipos[indiceTipos++] = tipo;
    }

    public void listarGastos(int mes, int ano){
        mes += 1;
        ano += 1900;
        for(int i = 0; i < indiceGastos; i++){
            Gasto gasto = gastos[i];
            Date data = gasto.getData();
            if(data.getMonth() + 1 == mes && data.getYear() + 1900 == ano){
                System.out.println(gasto.obterDescricao());
            }
        }
    }

    public void novoGasto(String descricao, Date data, double valor, TipoGasto tipo, FormaPagamento forma) {
        this.gastos[indiceGastos++] = new Gasto();
        this.gastos[indiceGastos-1].gasto(data, descricao, valor, tipo, forma);
    }

}