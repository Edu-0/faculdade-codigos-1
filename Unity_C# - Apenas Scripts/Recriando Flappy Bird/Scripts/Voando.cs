using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class Voando : MonoBehaviour
{
    #region teste
    public float velocidade = 5f;
    #endregion
    
    private Animator _anim;
    private float _velocity = 3f;
    private float _rotacao = 10f;
    private Rigidbody2D _rb2d;
    private GameOverHandler gameOverHandler;
    void Start()
    {
        _anim = GetComponent<Animator>();
        _rb2d = GetComponent<Rigidbody2D>();
        gameOverHandler = FindObjectOfType<GameOverHandler>();
    }

    // Update is called once per frame
    void Update()
    {
        if(Input.GetKeyDown(KeyCode.Space))
        {
            _anim.SetTrigger("BaterAsas");
            _rb2d.velocity = Vector2.zero; // Zerando a velocity para não somar com um já existente.
            _rb2d.velocity = Vector2.up * _velocity; // Aumentando a velocidade no eixo y (up, positivo)
        }
        
        transform.rotation = Quaternion.Euler(0f, 0f, _rb2d.velocity.y * _rotacao); // Velocity > 0, ângulo > 0 e velocity < 0, ângulo < 0 também. Um subindo e o outro caindo.
    }
    
    public void OnCollisionEnter2D(Collision2D collision)
    {
        if (collision.gameObject.CompareTag("Cano") || collision.gameObject.CompareTag("Chao"))
        {
            gameOverHandler.PerdeuOJogo();
        }
    }
}
