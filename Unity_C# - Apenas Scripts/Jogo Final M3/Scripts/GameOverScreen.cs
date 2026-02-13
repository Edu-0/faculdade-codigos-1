using System.Collections;
using System.Collections.Generic;
using TMPro;
using UnityEngine;
using UnityEngine.SceneManagement;

public class GameOverScreen : MonoBehaviour
{
    public TextMeshProUGUI textResultado;
    public GameObject spawner;
    public GameObject player;
    public GameObject target;
    string tagInimigo = "Inimigo";
    public void Setup(string resultado)
    {
        desabilitarObjetos();
        desabilitarInimigos();
        gameObject.SetActive(true);
        textResultado.text = resultado;
    }
    
    public void ReiniciarJogo()
    {
        SceneManager.LoadScene(1);
    }
    
    public void MainMenu()
    {
        SceneManager.LoadScene(0);
    }

    public void desabilitarInimigos()
    {
        GameObject[] objInimigos = GameObject.FindGameObjectsWithTag(tagInimigo);
        foreach (GameObject obj in objInimigos)
        {
            MonoBehaviour[] scripts = obj.GetComponents<MonoBehaviour>();
            foreach (MonoBehaviour script in scripts)
            {
                script.enabled = false;
            }
        }
    }

    public void desabilitarObjetos()
    {
        spawner.SetActive(false);
        target.SetActive(false);
        
        CharController charController = player.GetComponent<CharController>();
        charController.enabled = false;
    }
    
}
