using System.Collections;
using System.Collections.Generic;
using UnityEngine;

[System.Serializable]
public class ApostaPeso
{
    public string premio;
    public int peso;
}

public class RedemoinhoDaAposta : MonoBehaviour
{
    public float cooldown = 0.5f;
    private bool apostaBloqueada;
    public GameOverScreen gameOver;
    [SerializeField] private CharController charController;
    [SerializeField] private List<ApostaPeso> apostas = new List<ApostaPeso>();
    public AudioPlayerHandler audioHandler;

    private void Start()
    {
        audioHandler = GameObject.FindGameObjectWithTag("Audio").GetComponent<AudioPlayerHandler>();
        apostaBloqueada = false;
    }

    private void OnTriggerStay2D(Collider2D other)
    {
        if (other.CompareTag("Player") && apostaBloqueada == false)
        {
            if (Input.GetKey(KeyCode.E) && charController.dinheiro >= 10)
            {
                if (apostaBloqueada)return;
                
                charController.dinheiro -= 10;

                sortearPremio();
                
                apostaBloqueada = true;
                StartCoroutine(ResetarAposta());
            }
        }
    }
    
    private IEnumerator ResetarAposta()
    {
        yield return new WaitForSeconds(cooldown);
        apostaBloqueada = false;
    }


    private void sortearPremio()
    {
        string premioEscolhido = GirarRoleta();

        if (premioEscolhido != null)
        {
            if (premioEscolhido == "Chave")
            {
                Debug.Log(premioEscolhido);
                audioHandler.PlayAposta(audioHandler.chave);
                Ganhou();
            }
            else if (premioEscolhido == "Buff")
            {
                int buff = Random.Range(1, 3);
                audioHandler.PlayAposta(audioHandler.buff);
                switch (buff)
                {
                    case 1:
                        charController.dinheiro += 15;
                        Debug.Log("Ganhou dinheiro: " + charController.dinheiro);
                        break;
                    case 2:
                        charController.dano *= 1.1f;
                        Debug.Log("Ganhou ATK: " + charController.dano);
                        break;
                }
            }
            else if (premioEscolhido == "Vida")
            {
                audioHandler.PlayAposta(audioHandler.vida);
                GameHandler.vidas += 2;
                Debug.Log("Ganhou Vida: " + GameHandler.vidas);
            }
            else if (premioEscolhido == "Dano")
            {
                audioHandler.PlayAposta(audioHandler.dano);
                GameHandler.vidas -= 2;
                Debug.Log("Perdeu Vida: " + GameHandler.vidas);
            }
            else if (premioEscolhido == "Debuff")
            {
                int debuff = Random.Range(1, 3);
                audioHandler.PlayAposta(audioHandler.debuff);
                switch (debuff)
                {
                    case 1:
                        charController.dinheiro -= 5;
                        Debug.Log("Perdeu dinheiro: " + charController.dinheiro);
                        break;
                    case 2:
                        charController.dano *= 0.9f;
                        Debug.Log("Perdeu ATK: " + charController.dano);
                        break;
                }
            }
            else if (premioEscolhido == "Queijo Lendário")
            {
                Debug.Log(premioEscolhido);
                audioHandler.PlayAposta(audioHandler.queijoLendario);
                Perdeu();
            }
            else if (premioEscolhido == "Nada")
            {
                Debug.Log("Nada!");
                audioHandler.PlayAposta(audioHandler.nada);
            }
        }
    }
    
    private string GirarRoleta()
    {
        int pesoTotal = 0;
        foreach (ApostaPeso ap in apostas)
        {
            pesoTotal += ap.peso;
        }
        int escolha = Random.Range(0, pesoTotal);
        int acumulado = 0;

        foreach (ApostaPeso ap in apostas)
        {
            acumulado += ap.peso;
            if (acumulado > escolha)
            {
                return ap.premio;
            }
        }

        return null;
    }
    
    public void Perdeu()
    {
        gameOver.Setup("Perdeu!");
        audioHandler.PlayAposta(audioHandler.perda);
    }
    
    public void Ganhou()
    {
        gameOver.Setup("Ganhou!");
        audioHandler.PlayAposta(audioHandler.vitoria);
    }
}
