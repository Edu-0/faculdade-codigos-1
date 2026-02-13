/*
    GRUPO: EDUARDO JOSÉ DE SOUZA
*/

#include <iostream>
using namespace std;

struct Departamento{
    int codigo;
    string nome;
};

struct Dependente{
    int id;
    string nome;
    string parentesco;
    string nomeFuncionario;
};

struct LueDep{ // Lista de dependentes de um funcionario
    Dependente* dependente;
    LueDep* prox;
};

struct Funcionario{
    string cpf, nome, matricula;
    double salario;
    Departamento* depto = nullptr;
    LueDep* dep = nullptr;
};

struct NoLDE{
    Dependente* dep = nullptr;
    Departamento* depart = nullptr;
    Funcionario* func = nullptr;
    NoLDE *eloA = nullptr, *eloP = nullptr;
};

template <typename T>
struct NoAVL{
    T info;
    int alt;
    NoLDE *noDados;
    NoAVL <T> *esq = nullptr, *dir = nullptr;
};

struct Lde{
    NoLDE *comeco;
    NoLDE *fim;
    NoAVL <string> *raiz_func_cpf = NULL;
    NoAVL <string> *raiz_func_nome = NULL;
    NoAVL <int> *raiz_depart_cod = NULL;
    NoAVL <int> *raiz_dep_id = NULL;
};


template <typename T>
int altura(NoAVL <T> *raiz){
    return (raiz == NULL) ? 0 : raiz->alt;
}

template <typename T>
int calcular_altura(NoAVL <T> *raiz){
    int aE = altura(raiz->esq);
    int aD = altura(raiz->dir);
    return (aE > aD) ? aE+1 : aD+1;
}

template <typename T>
NoAVL <T> *rotacao_simples_esquerda(NoAVL <T> *k){
    NoAVL <T> *y = k->dir;
    NoAVL <T> *t2 = y->esq;

    k->dir = t2;
    y->esq = k;
    k->alt = calcular_altura(k);
    y->alt = calcular_altura(y);

    return y;
}

template <typename T>
NoAVL <T> *rotacao_dupla_esquerda(NoAVL <T> *k){
    NoAVL <T> *y = k->dir;
    NoAVL <T> *z = y->esq;
    NoAVL <T> *t2 = z->esq;
    NoAVL <T> *t3 = z->dir;

    k->dir = t2;
    y->esq = t3;
    z->esq = k;
    z->dir = y;
    k->alt = calcular_altura(k);
    y->alt = calcular_altura(y);
    z->alt = calcular_altura(z);

    return z;
}

template <typename T>
NoAVL <T> *rotacao_simples_direita(NoAVL <T> *k){
    NoAVL <T> *x = k->esq;
    NoAVL <T> *t2 = x->dir;

    x->dir = k;
    k->esq = t2;
    k->alt = calcular_altura(k);
    x->alt = calcular_altura(x);

    return x;
}

template <typename T>
NoAVL <T> *rotacao_dupla_direita(NoAVL <T> *k){
    NoAVL <T> *x = k->esq;
    NoAVL <T> *w = x->dir;
    NoAVL <T> *t2 = w->esq;
    NoAVL <T> *t3 = w->dir;

    x->dir = t2;
    k->esq = t3;
    w->esq = x;
    w->dir = k;
    x->alt = calcular_altura(x);
    k->alt = calcular_altura(k);
    w->alt = calcular_altura(w);

    return w;
}

template <typename T>
NoAVL <T> *rotacao_avl(NoAVL <T> *k){
    if(altura(k->esq) > altura(k->dir)){
        NoAVL <T> *x = k->esq;
        if(altura(x->esq) >= altura(x->dir))
            return rotacao_simples_direita(k);
        else
            return rotacao_dupla_direita(k);
    }
    else{
        NoAVL <T> *y = k->dir;
        if(altura(y->dir) >= altura(y->esq))
            return rotacao_simples_esquerda(k);
        else
            return rotacao_dupla_esquerda(k);
    }
}

template <typename T>
bool inserirAvl(NoAVL <T> *&raiz, T dado, NoLDE *no){
    bool flag;
    if(raiz == NULL){
        NoAVL <T> *novo = new NoAVL<T>;
        if(novo == NULL) return false;
        novo->info = dado;
        novo->alt = 1;
        novo->noDados = no;
        raiz = novo;
        return true;
    }
    if(raiz->info == dado) return false;
    if(dado < raiz->info)
        flag = inserirAvl(raiz->esq, dado, no);
    else
        flag = inserirAvl(raiz->dir, dado, no);
    if(flag){
        int aE = altura(raiz->esq);
        int aD = altura(raiz->dir);
        if(aE-aD == 2 || aE-aD == -2) raiz = rotacao_avl(raiz);
        raiz->alt = calcular_altura(raiz);
    }
    return flag;
}

template <typename T>
NoAVL <T> *buscar_valor_troca(NoAVL <T> *raiz){
    if(raiz->dir == NULL)
        return raiz;
    else
        return buscar_valor_troca(raiz->dir);
}

template <typename T>
bool retirarAvl(NoAVL <T> *&raiz, T dado){
    bool flag;

    if(raiz == NULL) return false;
    if(raiz->info == dado){
        NoAVL <T> *aux = raiz;
        if(raiz->esq == NULL && raiz->dir == NULL){ // No folha
            raiz = NULL;
            delete aux;
            return true;
        }
        if(raiz->esq != NULL && raiz->dir == NULL){ // Tem filho a esq
            raiz = raiz->esq;
            delete aux;
            return true;
        }
        if(raiz->esq == NULL && raiz->dir != NULL){ // Tem filho a dir
            raiz = raiz->dir;
            delete aux;
            return true;
        }
        // tem 2 filhos
        NoAVL <T> *troca = buscar_valor_troca(raiz->esq);
        raiz->info = troca->info;
        raiz->noDados = troca->noDados;
        return retirarAvl(raiz->esq, troca->info);
    }
    if(dado < raiz->info)
        flag = retirarAvl(raiz->esq, dado);
    else
        flag = retirarAvl(raiz->dir, dado);
    if(flag){
        int aE = altura(raiz->esq);
        int aD = altura(raiz->dir);
        if(aE-aD == 2 || aE-aD == -2) raiz = rotacao_avl(raiz);
        raiz->alt = calcular_altura(raiz);
    }
    return flag;
}

template <typename T>
NoLDE * pesquisarAvl(NoAVL <T> *raiz, T dado){
    if(raiz == NULL) return NULL;
    if(raiz->info == dado) return raiz->noDados;
    if(dado < raiz->info)
        return pesquisarAvl(raiz->esq, dado);
    else
        return pesquisarAvl(raiz->dir, dado);
}
template <typename T>
void liberarAvl(NoAVL <T> *raiz){
    if(raiz == NULL) return;
    liberarAvl(raiz->esq);
    liberarAvl(raiz->dir);
    delete raiz;
}

void inicializarLde(Lde &lista){
    lista.comeco = NULL;
    lista.fim = NULL;
}

bool inserirFuncionario(Lde &lista, Funcionario *func){
    NoLDE *novo = new NoLDE;
    if(novo == NULL) return false;

    novo->func = func;
    novo->eloA = NULL;
    novo->eloP = NULL;

    // Inserir os valores nas AVL
    inserirAvl(lista.raiz_func_cpf, func->cpf, novo);
    inserirAvl(lista.raiz_func_nome, func->nome, novo);

    if(lista.comeco == NULL){ // Caso 1 - Inserir no inicio
        lista.comeco = novo;
        lista.fim = novo;
    } else { // Caso 2 - Inserir no final
        lista.fim->eloP = novo;
        novo->eloA = lista.fim;
        lista.fim = novo;
    }
    return true;
}

bool inserirDepartamento(Lde &lista, Departamento *depart){
    NoLDE *novo = new NoLDE;
    if(novo == NULL) return false;

    novo->depart = depart;
    novo->eloA = NULL;
    novo->eloP = NULL;

    // Inserir os valores nas AVL
    inserirAvl(lista.raiz_depart_cod, depart->codigo, novo);

    if(lista.comeco == NULL){ // Caso 1 - Inserir no inicio
        lista.comeco = novo;
        lista.fim = novo;
    } else { // Caso 2 - Inserir no final
        lista.fim->eloP = novo;
        novo->eloA = lista.fim;
        lista.fim = novo;
    }
    return true;
}

bool inserirDependente(Lde &lista, Dependente *dep){
    NoLDE *novo = new NoLDE;
    if(novo == NULL) return false;

    novo->dep = dep;
    novo->eloA = NULL;
    novo->eloP = NULL;

    // Inserir os valores nas AVL
    inserirAvl(lista.raiz_dep_id, dep->id, novo);
    
    if(lista.comeco == NULL){ // Caso 1 - Inserir no inicio
        lista.comeco = novo;
        lista.fim = novo;
    } else { // Caso 2 - Inserir no final
        lista.fim->eloP = novo;
        novo->eloA = lista.fim;
        lista.fim = novo;
    }
    return true;
}

NoLDE * pesquisarFuncionarioCPF(Lde &lista, string cpf){
    return pesquisarAvl(lista.raiz_func_cpf, cpf);
}

NoLDE * pesquisarFuncionarioNome(Lde &lista, string nome){
    return pesquisarAvl(lista.raiz_func_nome, nome);
}

NoLDE * pesquisarDepartamentoCodigo(Lde &lista, int codigo){
    return pesquisarAvl(lista.raiz_depart_cod, codigo);
}

NoLDE * pesquisarDependenteID(Lde &lista, int id){
    return pesquisarAvl(lista.raiz_dep_id, id);
}

void retirarDependenteFuncionario(Funcionario* func, int idDep){ // Retira um dependente de um funcionario
    if(func == nullptr || func->dep == nullptr) return;

    LueDep* atual = func->dep;
    LueDep* anterior = nullptr;

    while(atual != nullptr){
        if(atual->dependente->id == idDep){
            if(anterior == nullptr){ // Caso 1 - Início
                func->dep = atual->prox;
            }else{ // Caso 2 - Meio
                anterior->prox = atual->prox;
            }
            delete atual;
            return;
        }
        anterior = atual;
        atual = atual->prox;
    }
}

bool retirarDependente(Lde &lista, int id){
    if(lista.comeco == NULL) return false;
    NoLDE *aux = pesquisarDependenteID(lista, id);

    if(aux == NULL) return false;

    if(aux == lista.comeco){
        if(aux == lista.fim){ // caso 1
            lista.comeco = NULL;
            lista.fim = NULL;
        } else { // Caso 2
            lista.comeco = aux->eloP;
            lista.comeco->eloA = NULL;
        }
    }
    else if(aux == lista.fim){ // Caso 3
        lista.fim = aux->eloA;
        lista.fim->eloP = NULL;
    }
    else{ // Caso 4
        NoLDE *ant = aux->eloA;
        NoLDE *prox = aux->eloP;
        ant->eloP = prox;
        prox->eloA = ant;
    }

    NoLDE* funcRemover = pesquisarFuncionarioNome(lista, aux->dep->nomeFuncionario);
    if(funcRemover != nullptr){
        retirarDependenteFuncionario(funcRemover->func, aux->dep->id); // Retira o dependente do funcionario
    }

    // Retirada AVL
    retirarAvl(lista.raiz_dep_id, aux->dep->id);

    delete aux->dep; // Liberar o dependente
    delete aux; // Liberar o no da lista
    return true;
}

bool retirarFuncionarioCPF(Lde &lista, string cpf){
    if(lista.comeco == NULL) return false;
    NoLDE *aux = pesquisarFuncionarioCPF(lista, cpf);

    if(aux == NULL) return false;

    if(aux == lista.comeco){
        if(aux == lista.fim){ // Caso 1 - Remover o unico elemento
            lista.comeco = NULL;
            lista.fim = NULL;
        } else { // Caso 2 - Remover o primeiro elemento
            lista.comeco = aux->eloP;
            lista.comeco->eloA = NULL;
        }
    }
    else if(aux == lista.fim){ // Caso 3 - Remover o ultimo elemento
        lista.fim = aux->eloA;
        lista.fim->eloP = NULL;
    }
    else{ // Caso 4 - Remover um elemento do meio
        NoLDE *ant = aux->eloA;
        NoLDE *prox = aux->eloP;
        ant->eloP = prox;
        prox->eloA = ant;
    }

    // Retirada AVL
    retirarAvl(lista.raiz_func_cpf, aux->func->cpf);
    retirarAvl(lista.raiz_func_nome, aux->func->nome);

    LueDep* depAtual = aux->func->dep;
    while(depAtual != nullptr){ // Liberar cada dependente da lista
        int idDep = depAtual->dependente->id;
        LueDep* depProx = depAtual->prox;
        retirarDependente(lista, idDep); // Retira o dependente da lista de dependentes
        depAtual = depProx;
    }

    delete aux->func; // Liberar o funcionario
    delete aux; // Liberar o no da lista
    return true;
}

bool retirarFuncionarioNome(Lde &lista, string nome){
    if(lista.comeco == NULL) return false;
    NoLDE *aux = pesquisarFuncionarioNome(lista, nome);

    if(aux == NULL) return false;

    if(aux == lista.comeco){
        if(aux == lista.fim){ // Caso 1 - Remover o unico elemento
            lista.comeco = NULL;
            lista.fim = NULL;
        } else { // Caso 2 - Remover o primeiro elemento
            lista.comeco = aux->eloP;
            lista.comeco->eloA = NULL;
        }
    }
    else if(aux == lista.fim){ // Caso 3 - Remover o ultimo elemento
        lista.fim = aux->eloA;
        lista.fim->eloP = NULL;
    }
    else{ // Caso 4 - Remover um elemento do meio
        NoLDE *ant = aux->eloA;
        NoLDE *prox = aux->eloP;
        ant->eloP = prox;
        prox->eloA = ant;
    }

    // Retirada AVL
    retirarAvl(lista.raiz_func_cpf, aux->func->cpf);
    retirarAvl(lista.raiz_func_nome, aux->func->nome);

    LueDep* depAtual = aux->func->dep;
    while(depAtual != nullptr){ // Liberar cada dependente da lista
        int idDep = depAtual->dependente->id;
        LueDep* depProx = depAtual->prox;
        retirarDependente(lista, idDep); // Retira o dependente da lista de dependentes
        depAtual = depProx;
    }

    delete aux->func; // Liberar o funcionario
    delete aux; // Liberar o no da lista
    return true;
}

bool retirarDepartamento(Lde &lista, int codigo){
    if(lista.comeco == NULL) return false;
    NoLDE *aux = pesquisarDepartamentoCodigo(lista, codigo);

    if(aux == NULL) return false;

    if(aux == lista.comeco){
        if(aux == lista.fim){ // Caso 1
            lista.comeco = NULL;
            lista.fim = NULL;
        } else { // Caso 2
            lista.comeco = aux->eloP;
            lista.comeco->eloA = NULL;
        }
    }
    else if(aux == lista.fim){ // Caso 3
        lista.fim = aux->eloA;
        lista.fim->eloP = NULL;
    }
    else{ // Caso 4
        NoLDE *ant = aux->eloA;
        NoLDE *prox = aux->eloP;
        ant->eloP = prox;
        prox->eloA = ant;
    }

    // Retirada AVL
    retirarAvl(lista.raiz_depart_cod, aux->depart->codigo);

    delete aux->depart; // Liberar o departamento
    delete aux; // Liberar o no da lista
    return true;
}

void mostrarFuncionarios(NoAVL<string>* raiz, bool dependentes){
    if (raiz == NULL) return;
    mostrarFuncionarios(raiz->esq, dependentes);
    if (raiz->noDados->func != nullptr) {
        cout << "Funcionario: " << raiz->noDados->func->cpf << " - " << raiz->noDados->func->nome << " - " << raiz->noDados->func->matricula << " - " << raiz->noDados->func->depto->nome << " - R$" << raiz->noDados->func->salario << endl;
        if(dependentes){ // Se for para mostrar os dependentes, mostra
            LueDep* aux2 = raiz->noDados->func->dep;
            cout << "Dependentes: " << endl;
            if (aux2 == nullptr) cout << "\tNenhum dependente cadastrado" << endl;
            else{
                while(aux2 != nullptr){
                    cout << "\t" << aux2->dependente->id << " - " << aux2->dependente->nome << " - " << aux2->dependente->parentesco << endl;
                    aux2 = aux2->prox;
                }
            }
        }
    }
    mostrarFuncionarios(raiz->dir, dependentes);
}

void mostrarDepartamentos(NoAVL<int>* raiz){
    if( raiz == NULL ) return;
    mostrarDepartamentos(raiz->esq);
    cout << raiz->noDados->depart->codigo << " - " << raiz->noDados->depart->nome << endl;
    mostrarDepartamentos(raiz->dir);
}

void mostrarDependentes(NoAVL<int>* raiz){
    if( raiz == NULL ) return;
    mostrarDependentes(raiz->esq);
    cout << "\t" << raiz->noDados->dep->id << " - " << raiz->noDados->dep->nome << " - " << raiz->noDados->dep->parentesco << " - " << raiz->noDados->dep->nomeFuncionario << endl;
    mostrarDependentes(raiz->dir);
}

void imprimirFuncDepart(int codigo, NoAVL<string> *raiz){
    if (raiz == NULL) return;
    imprimirFuncDepart(codigo, raiz->esq);
    if (raiz->noDados->func != nullptr && raiz->noDados->func->depto != nullptr) {
        if(raiz->noDados->func->depto->codigo == codigo) cout << "Funcionario: " << raiz->noDados->func->cpf << " - " << raiz->noDados->func->nome << " - " << raiz->noDados->func->depto->nome << endl;
    }
    imprimirFuncDepart(codigo, raiz->dir);
}

void liberarLde(Lde &lista){ // Liberar memória da lista duplamente encadeada
    NoLDE *prox, *aux = lista.comeco;
    while(aux != NULL){
        prox = aux->eloP;

        if(aux->func != nullptr){
            LueDep* depAtual = aux->func->dep;
            while(depAtual != nullptr){
                LueDep* depProximo = depAtual->prox;
                delete depAtual;
                depAtual = depProximo;
            }
            delete aux->func;
        }

        if(aux->depart != nullptr){
            delete aux->depart;
        }

        if(aux->dep != nullptr){
            delete aux->dep;
        }

        delete aux;
        aux = prox;
    }
    liberarAvl(lista.raiz_dep_id);
    liberarAvl(lista.raiz_depart_cod);
    liberarAvl(lista.raiz_func_cpf);
    liberarAvl(lista.raiz_func_nome);
    lista.raiz_dep_id = NULL;
    lista.raiz_depart_cod = NULL;
    lista.raiz_func_cpf = NULL;
    lista.raiz_func_nome = NULL;
    lista.comeco = NULL;
    lista.fim = NULL;
}
