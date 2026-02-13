using System.Collections;
using System.Collections.Generic;
using TMPro;
using UnityEngine;

public class BestScore : MonoBehaviour
{
    public TextMeshProUGUI texto;
    void Update()
    {
        texto.text = "Best Score " + GerenciadorDeJogo.instance.bestScore.ToString();
    }
}
