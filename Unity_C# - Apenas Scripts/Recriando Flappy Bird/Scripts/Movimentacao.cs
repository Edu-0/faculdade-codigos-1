using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class Movimentacao : MonoBehaviour
{
    public static float velocidadeBase = -2f;
    public float velocidadeIncremento;
    public GameObject canos;

    public Pontuacao pontuacao;
    void Start()
    {
        pontuacao = FindObjectOfType<Pontuacao>();
        velocidadeIncremento = velocidadeBase - pontuacao.score / 10f;
    }
    
    void Update()
    {
        canos.transform.position += new Vector3(velocidadeIncremento * Time.deltaTime, 0, 0);
    }
}
