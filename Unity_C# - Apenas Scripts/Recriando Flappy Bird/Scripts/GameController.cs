using System.Collections;
using System.Collections.Generic;
using TMPro;
using UnityEngine;

public class GameController : MonoBehaviour
{
    public bool jogoIniciado = false;
    public TextMeshProUGUI textoBestScore;
    public int bestScore;
    [SerializeField] private GameObject _comecarCanvas;
    void Start()
    {
        bestScore = PlayerPrefs.GetInt("bestScore");
        Time.timeScale = 0;
        textoBestScore.text = "Best Score " + bestScore.ToString();
        _comecarCanvas.SetActive(true);
    }
    
    void Update()
    {
        if (!jogoIniciado && Input.GetKeyDown(KeyCode.Space))
        {
            _comecarCanvas.SetActive(false);
            IniciarJogo();
        }
    }

    public void IniciarJogo()
    {
        jogoIniciado = true;
        Time.timeScale = 1;
    }
}
