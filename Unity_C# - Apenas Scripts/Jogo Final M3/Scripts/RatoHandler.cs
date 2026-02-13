using System;
using System.Collections;
using System.Collections.Generic;
using UnityEngine;

[System.Serializable]
public class RatoPeso
{
    public GameObject prefabRato;
    public int peso;
    public int vida;
    public float velocidade;
    public int dano;
}

public class RatoHandler : MonoBehaviour
{
    public List<RatoPeso> ratos = new List<RatoPeso>();
    public AudioPlayerHandler audioHandler;
    
    private void Start()
    {
        audioHandler = GameObject.FindGameObjectWithTag("Audio").GetComponent<AudioPlayerHandler>();
    }

    public void MatarRato()
    {
        audioHandler.PlayAposta(audioHandler.matar);
    }
}
