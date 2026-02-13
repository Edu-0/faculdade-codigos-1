using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class ContagemPontos : MonoBehaviour
{
    public Pontuacao pontuacaoScript;

    public Criador criador;

    public MoverChao moverChao;

    void Start()
    {
        pontuacaoScript = FindObjectOfType<Pontuacao>();
        criador = FindObjectOfType<Criador>();
        moverChao = FindObjectOfType<MoverChao>();
    }
    private void OnTriggerEnter2D(Collider2D collision)
    {
        if(collision.gameObject.CompareTag("Player"))
        {
            if(criador.esperaMaxima > 0.5f) criador.esperaMaxima = criador.esperaMaxima - 0.05f;
            moverChao.velocidadeChao += 0.05f;
            pontuacaoScript.score += 1;
            pontuacaoScript.AtualizarScore(pontuacaoScript.score);
        }
    }
}
