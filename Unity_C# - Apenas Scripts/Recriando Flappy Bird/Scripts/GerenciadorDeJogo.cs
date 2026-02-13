using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class GerenciadorDeJogo : MonoBehaviour
{
    public static GerenciadorDeJogo instance; // Coloco o static para td mundo conseguir acessar o Gerenciador de jogos.
    public int bestScore;

    private void Awake()
    {
        if (instance == null)
        {
            instance = this; // A instanciação será esse mesmo arquivo. Será usado para quando quiser acessar o bestScore; Coloco: GerenciadorDeJogo.instance.[O que quero acessar aqui]
            DontDestroyOnLoad(this);
        }
        else
        {
            Destroy(gameObject);
        }
    }

    public void UpdateHighScore(int score)
    {
        if (score > bestScore)
        {
            bestScore = score;
        }
    }
    
}
