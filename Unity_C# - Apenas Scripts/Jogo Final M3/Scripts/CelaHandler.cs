using System;
using System.Collections;
using System.Collections.Generic;
using Unity.VisualScripting;
using UnityEngine;

public class CelaHandler : MonoBehaviour
{
    private GameHandler gameHandler;
    public AudioPlayerHandler audioHandler;

    private void Start()
    {
        audioHandler = GameObject.FindGameObjectWithTag("Audio").GetComponent<AudioPlayerHandler>();
        gameHandler = GameObject.Find("GameHandler").GetComponent<GameHandler>();
    }

    void OnTriggerStay2D(Collider2D other)
    {
        if (other.CompareTag("Inimigo"))
        {
            var atkComponent = other.GetComponent<IAtaque>();
            GameHandler.vidas -= atkComponent.GetAtk();
            audioHandler.PlaySfx(audioHandler.danoJaula);
            Destroy(other.GameObject());
        }
        if (GameHandler.vidas >= 0)
        {
            gameHandler.AtualizarVidas(GameHandler.vidas/2);
        }
        else
        {
            gameHandler.AtualizarVidas(0);
        }
    }
}
