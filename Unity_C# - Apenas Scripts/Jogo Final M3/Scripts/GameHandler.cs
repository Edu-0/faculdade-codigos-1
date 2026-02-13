using System.Collections;
using System.Collections.Generic;
using TMPro;
using UnityEngine;
using UnityEngine.SceneManagement;

public class GameHandler : MonoBehaviour
{
    public GameOverScreen gameOver;
    public static int vidas;
    public static int dinheiro;
    public CharController charController;
    public TextMeshProUGUI textoVidas;
    public TextMeshProUGUI textoDinheiro;
    public AudioPlayerHandler audioHandler;
    void Start()
    {
        charController = FindObjectOfType<CharController>();
        audioHandler = GameObject.FindGameObjectWithTag("Audio").GetComponent<AudioPlayerHandler>();
        dinheiro = charController.dinheiro;
        vidas = 6;
        textoVidas.text = "Vidas: " + (vidas/2).ToString();
        textoDinheiro.text = "Dinheiro: " + dinheiro.ToString();
    }

    public void AtualizarVidas(int vidas)
    {
        textoVidas.text = "Vidas: " + vidas.ToString();
        if (vidas <= 0)
        {
            Perdeu();
        }
    }
    
    public void AtualizarDinheiro(int dinheiro)
    {
        textoDinheiro.text = "Dinheiro: " + dinheiro.ToString();
    }

    public void Perdeu()
    {
        gameOver.Setup("Perdeu!");
        audioHandler.PlaySfx(audioHandler.perda);
    }
    
}
