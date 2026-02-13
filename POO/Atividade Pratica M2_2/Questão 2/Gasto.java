package gastos;

import java.util.Date;

/**
 *
 * @author Eduardo José de Souza
 */
public class Gasto {
    private Date data;
    private String descricao;
    private double valor;

    private TipoGasto tipo;
    private FormaPagamento forma;

    public void gasto(Date data, String descricao, double valor, TipoGasto tipo, FormaPagamento forma) {
        this.data = data;
        this.descricao = descricao;
        this.valor = valor;
        this.tipo = tipo;
        this.forma = forma;
    }

    public String obterDescricao() {

        descricao = "Data: " + data.toString() + " | Tipo: " + tipo.getDescricao() + " | Forma de Pagamento: " + forma.getDescricao() + " | Valor: R$ " + String.format("%.2f", valor) + " | Descrição: " + descricao;

        return descricao;
    }

    public Date getData() {
        return data;
    }

}