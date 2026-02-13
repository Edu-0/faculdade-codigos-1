using TMPro;
using UnityEngine;
using UnityEngine.SceneManagement;

public class GameOverHandler : MonoBehaviour
{
    public static bool Perdeu = false;
    public TextMeshProUGUI perdeuText;
    public Pontuacao pontuacaoScript;

    [SerializeField] private GameObject _gameOverCanvas;

    void Start()
    {
        pontuacaoScript = FindObjectOfType<Pontuacao>();
    }
    
    public void PerdeuOJogo()
    {
        Perdeu = true;
        GerenciadorDeJogo.instance.UpdateHighScore(pontuacaoScript.score);
        _gameOverCanvas.SetActive(true);
        Time.timeScale = 0;
    }

    public void ReiniciarJogo()
    {
        Time.timeScale = 1;
        SceneManager.LoadScene(SceneManager.GetActiveScene().buildIndex);
        Perdeu = false;
    }
    
    void Update()
    {
        if (Perdeu == true && Input.GetKeyDown(KeyCode.Space))
        {
            ReiniciarJogo();
        }
    }
}