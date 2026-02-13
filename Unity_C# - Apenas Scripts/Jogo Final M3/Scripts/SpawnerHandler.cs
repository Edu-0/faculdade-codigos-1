using System.Collections.Generic;
using Unity.VisualScripting;
using UnityEngine;

public class SpawnerHandler : MonoBehaviour{
    private float _espera;
    public float _esperaMaxima = 2f;
    private Vector2 spawnerPos;
    private Vector2 randY;
    public RatoHandler ratoHandler;
    void Start()
    {
        spawnerPos = transform.position;
    }
    
    void Update()
    {
        if(_espera > _esperaMaxima)
        {
            randY = new Vector2(spawnerPos.x, Random.Range(-3.5f, 3f));
            GameObject ratoEscolhido = SpawnRatoPeso();
            Instantiate(ratoEscolhido, randY, Quaternion.identity);
            _espera = 0;
        }
        _espera += Time.deltaTime;
    }

    private GameObject SpawnRatoPeso()
    {
        int pesoTotal = 0;
        foreach (RatoPeso rato in ratoHandler.ratos)
        {
            pesoTotal += rato.peso;
        }
        
        int escolha = Random.Range(0, pesoTotal);

        int acumulado = 0;
        
        foreach (RatoPeso rato in ratoHandler.ratos)
        {
            acumulado += rato.peso;
            if (acumulado > escolha)
            {
                return rato.prefabRato;
            }
        }

        return null;
    }
}
