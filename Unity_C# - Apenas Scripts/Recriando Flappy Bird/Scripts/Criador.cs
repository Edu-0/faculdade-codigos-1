using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class Criador : MonoBehaviour
{
    public GameObject prefabCano;
    
    private Vector3 _posCano;
    
    private float _espera;
    public float esperaMaxima = 1.5f;
    
    void Start()
    {
        InvocadorDeCanos();
    }
    
    void Update()
    {
        if (_espera > esperaMaxima)
        {
            InvocadorDeCanos();
            _espera = 0;
        }
        _espera += Time.deltaTime;
    }

    private void InvocadorDeCanos()
    {
        _posCano = transform.position + new Vector3(0, Random.Range(-0.60f, 0.8f), 0);
        prefabCano = Instantiate(prefabCano, _posCano, Quaternion.identity);
    }
}
