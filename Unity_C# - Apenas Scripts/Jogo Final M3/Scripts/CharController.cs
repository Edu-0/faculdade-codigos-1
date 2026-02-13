using System;
using UnityEngine;
using System.Collections;

public class CharController : MonoBehaviour
{
    public Animator animator;
    public float walkSpeed;
    private Rigidbody2D rb;
    private Vector2 lastDirection = Vector2.up;
    private Camera cam;
    private SpriteRenderer spriteRenderer;
    private BoxCollider2D boxCollider;
    public float dano = 10f;
    public Transform attackPoint;
    public float attackRange = 1.1f;
    public LayerMask enemyLayers;
    public GameHandler gameHandler;
    public AudioPlayerHandler audioHandler;
    
    public float cooldown = 0.5f;
    private bool ataqueBloquado;

    public int dinheiro;
    
    void Start()
    {
        audioHandler = GameObject.FindGameObjectWithTag("Audio").GetComponent<AudioPlayerHandler>();
        dinheiro = 0;
        rb = GetComponent<Rigidbody2D>();
        gameHandler = GameObject.Find("GameHandler").GetComponent<GameHandler>();
        boxCollider = GetComponent<BoxCollider2D>();
        spriteRenderer = GetComponent<SpriteRenderer>();
        walkSpeed = 7f;
        cam = Camera.main;
    }
    
    void Update()
    {
        Vector2 direction = Vector2.zero;
        
        if (Input.GetKey(KeyCode.W)) direction += Vector2.up;
        if (Input.GetKey(KeyCode.S)) direction += Vector2.down;
        if (Input.GetKey(KeyCode.A)) direction += Vector2.left;
        if (Input.GetKey(KeyCode.D)) direction += Vector2.right;
        
        if (Input.GetKeyDown(KeyCode.A)) transform.rotation = Quaternion.Euler(0, -180, 0);
        
        if (Input.GetKeyDown(KeyCode.D)) transform.rotation = Quaternion.Euler(0, 0, 0);

        if (rb.velocity.magnitude > 0f)
        {
            animator.SetBool("Andando", true);
        }
        else
        {
            animator.SetBool("Andando", false);
        }

        if (Input.GetKeyDown(KeyCode.LeftArrow) && ataqueBloquado == false)
        {
            transform.rotation = Quaternion.Euler(0, -180, 0);
            animator.SetTrigger("Atacar");
        }
        if (Input.GetKeyDown(KeyCode.RightArrow) && ataqueBloquado == false)
        {
            transform.rotation = Quaternion.Euler(0, 0, 0);
            animator.SetTrigger("Atacar");
        }
        
        if(direction != Vector2.zero) lastDirection = direction;
        rb.velocity = direction.normalized * walkSpeed;
        
        Vector3 newPos = transform.position;
        float screenLimitX = cam.aspect * cam.orthographicSize;
        float screenLimitY = cam.orthographicSize;
        
        newPos.x = Mathf.Clamp(newPos.x, -screenLimitX, screenLimitX);
        newPos.y = Mathf.Clamp(newPos.y, -screenLimitY, screenLimitY);
        
        transform.position = newPos;
        gameHandler.AtualizarDinheiro(dinheiro);
    }

    void TamanhoCollider()
    {
        if (boxCollider && spriteRenderer)
        {
            boxCollider.size = spriteRenderer.size;
            boxCollider.offset = Vector2.zero;
        }
    }

    private void LateUpdate()
    {
        TamanhoCollider();
    }
    
    private void Atacar()
    {
        if (ataqueBloquado)
        {
            return;
        }

        ataqueBloquado = true;
        StartCoroutine(ResetarAtaque());
        
        audioHandler.PlayAtk(audioHandler.ataque);
        
        Collider2D[] hitEnemies = Physics2D.OverlapCircleAll(attackPoint.position, attackRange, enemyLayers);
        
        foreach (Collider2D enemy in hitEnemies)
        {
            if (enemy.CompareTag("Inimigo"))
            {
                var vidaComponent = enemy.GetComponent<IVida>();
                if (vidaComponent != null)
                {
                    vidaComponent.Dano(dano);
                }
            }
        }
    }

    private IEnumerator ResetarAtaque()
    {
        yield return new WaitForSeconds(cooldown); // Ajuste o tempo conforme necessário
        ataqueBloquado = false;
    }

    public void Caminhar()
    {
        audioHandler.PlayWalking(audioHandler.andando);
    }
    
}
