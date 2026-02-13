using System.Collections;
using System.Collections.Generic;
using TMPro;
using UnityEngine;

public class Pontuacao : MonoBehaviour
{
    public TextMeshProUGUI textoScore;
    public TextMeshProUGUI textoBestScore;
    public int score;
    void Start()
    {
        score = 0;
        textoScore.text = "Score " + score.ToString();
        textoBestScore.text = "Best Score " + GerenciadorDeJogo.instance.bestScore.ToString();
    }
    
    public void AtualizarScore(int novoScore)
    {
        score = novoScore;
        textoScore.text = "Score " + score.ToString();
    }
}