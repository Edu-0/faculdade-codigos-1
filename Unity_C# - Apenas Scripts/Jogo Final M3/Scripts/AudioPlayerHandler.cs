using System;
using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class AudioPlayerHandler : MonoBehaviour
{
    public List<AudioClip> musicas = new List<AudioClip>();
    [SerializeField]private AudioSource musicSource;
    [SerializeField]private AudioSource SFXSource;
    [SerializeField]private AudioSource andandoSource;
    [SerializeField]private AudioSource ataqueSource;
    [SerializeField] private AudioSource apostaSource;

    [Header("Aposta!")]
    public AudioClip vida;
    public AudioClip dano;
    public AudioClip buff;
    public AudioClip debuff;
    public AudioClip vitoria;
    public AudioClip perda;
    public AudioClip chave;
    public AudioClip queijoLendario;
    public AudioClip nada;

    public AudioClip ataque;
    public AudioClip danoJaula;
    public AudioClip andando;
    public AudioClip matar;
    
    private int musicIndex = 0;
    
    private void Start()
    {
        if (!musicSource.clip)
        {
            musicSource.clip = musicas[musicIndex];
            musicSource.Play();
        }
    }

    private void Update()
    {
        if (!musicSource.isPlaying)
        {
            ChangeMusic();
        }
    }

    private void ChangeMusic()
    {
        musicIndex++;
        if(musicIndex >= musicas.Count) musicIndex = 0;
        musicSource.clip = musicas[musicIndex];
        musicSource.Play();
    }

    public void PlaySfx(AudioClip clip)
    {
        SFXSource.PlayOneShot(clip);
    }
    
    public void PlayWalking(AudioClip clip)
    {
        andandoSource.PlayOneShot(clip);
    }
    
    public void PlayAtk(AudioClip clip)
    {
        ataqueSource.PlayOneShot(clip);
    }
    
    public void PlayAposta(AudioClip clip)
    {
        ataqueSource.PlayOneShot(clip);
        
    }
    
}
