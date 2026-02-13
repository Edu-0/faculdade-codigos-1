/*
    GRUPO: EDUARDO JOSÉ DE SOUZA
*/

#include <iostream>
#include <string>
#include "cadastros.hpp"
using namespace std;

void inserir(Lde &lista){
    char op;

    string departNome, parentesco, cpf, depNome, funcNome, matricula;

    int codigo, id;

    double salario;

    cout << "Escolha uma opcao para inserir: " << endl;
    cout << "1 - Funcionario" << endl;
    cout << "2 - Departamento" << endl;
    cout << "3 - Dependente" << endl;
    cin >> op;

    switch (op)
    {
    case '1':{
        cin.ignore();
        cout << "Insira o nome do funcionario: " << endl;
        getline(cin, funcNome);
        cout << "Insira o cpf do funcionario: " << endl;
        getline(cin, cpf);
        cout << "Insira a matricula do funcionario: " << endl;
        getline(cin, matricula);
        cout << "Insira o seu salario: " << endl;
        cin >> salario;

        if(pesquisarFuncionarioCPF(lista, cpf) != nullptr){
            cout << "ERRO: CPF ja cadastrado!" << endl;
            break;
        }

        cout << "Escolha um departamento (insira o codigo): " << endl;
        if(lista.raiz_depart_cod == nullptr){
            cout << "Nenhum departamento encontrado! Cadastre um primeiro" << endl;
            break;
        }
        
        mostrarDepartamentos(lista.raiz_depart_cod);
        cin >> codigo;

        NoLDE* depto = pesquisarDepartamentoCodigo(lista, codigo);

        if(depto == nullptr){
            cout << "ERRO: Nenhum departamento cadastrado com o seguinte codigo: " << codigo << "!" << endl;
            break;
        }
        
        Funcionario* funcionario = new Funcionario;
        funcionario->nome = funcNome;
        funcionario->cpf = cpf;
        funcionario->matricula = matricula;
        funcionario->salario = salario;
        funcionario->depto = depto->depart;

        inserirFuncionario(lista, funcionario);

        cout << "Insercao realizada com sucesso!" << endl;

        break;
    }
    case '2':{
        cin.ignore();
        cout << "Insira o nome do departamento: " << endl;
        getline(cin, departNome);
        cout << "Insira o codigo do departamento: " << endl;
        cin >> codigo;

        if(pesquisarDepartamentoCodigo(lista, codigo) != nullptr){
            cout << "ERRO: Codigo ja cadastrado com um departamento!" << endl;
            break;
        }

        Departamento* departamento = new Departamento;
        departamento->nome = departNome;
        departamento->codigo = codigo;


        inserirDepartamento(lista, departamento);
        
        cout << "Insercao realizada com sucesso!" << endl;

        break;
    }
    case '3':{
        cout << "Insira o ID do dependente: " << endl;
        cin >> id;
        
        if(pesquisarDependenteID(lista, id) != nullptr){
            cout << "ERRO: ID ja cadastrado! Tente novamente." << endl;
            break;
        }

        cin.ignore();
        cout << "Insira o nome do funcionario: " << endl;
        getline(cin, funcNome);
        
        NoLDE* funcPesquisa = pesquisarFuncionarioNome(lista, funcNome);

        if(funcPesquisa == nullptr){
            cout << "Nenhum funcionario com o nome " << funcNome << " cadastrado!" << endl;
            break;
        }

        cout << "Insira o nome do dependente: " << endl;
        getline(cin, depNome);
        
        cout << "Insira o parantesco com o funcionario: " << endl;
        getline(cin, parentesco);
        

        Dependente* dependente = new Dependente;
        dependente->nome = depNome;
        dependente->parentesco = parentesco;
        dependente->id = id;
        dependente->nomeFuncionario = funcNome;
        
        inserirDependente(lista, dependente);

        LueDep* novoDependente = new LueDep;
        novoDependente->dependente = dependente;
        novoDependente->prox = funcPesquisa->func->dep;
        funcPesquisa->func->dep = novoDependente;

        cout << "Insercoes realizadas com sucesso!" << endl;

        break;
    }
    default:
        cout << "Opcao invalida!" << endl;
        break;
    }

}

void remover(Lde &lista){
    char op, opFunc;
    string cpf, nome;
    int codigo, id;

    cout << "Escolha uma opcao para inserir: " << endl;
    cout << "1 - Remover Funcionario" << endl;
    cout << "2 - Remover Departamento" << endl;
    cout << "3 - Remover Dependente" << endl;

    cin >> op;

    switch (op)
    {
    case '1':
        cout << "Deseja remover o usuario por CPF (1) ou nome (2)?" << endl;
        cin >> opFunc;
        switch (opFunc)
        {
        case '1':
            cin.ignore();
            cout << "Digite o CPF: ";
            getline(cin, cpf);
            cout << endl;
            if(retirarFuncionarioCPF(lista, cpf))
                cout << "Retirada com sucesso" << endl;
            else
                cout << "Erro ao retirar. CPF nao encontrado." << endl;
            break;
        case '2':
            cin.ignore();
            cout << "Digite o nome: ";
            getline(cin, nome);
            cout << endl;
            if(retirarFuncionarioNome(lista, nome))
                cout << "Retirada com sucesso" << endl;
            else
                cout << "Erro ao retirar. Nome nao encontrado." << endl;
            break;
        default:
            cout << "Opcao invalida!" << endl;
            break;
        }
        break;
    case '2':
        cout << "Digite o codigo do Departamento: ";
        cin >> codigo;
        cout << endl;
        if(retirarDepartamento(lista, codigo))
            cout << "Retirada com sucesso" << endl;
        else
            cout << "Erro ao retirar. Codigo nao encontrado." << endl;
        break;
    case '3':
        cout << "Digite o codigo do Dependente: ";
        cin >> id;
        cout << endl;
        if(retirarDependente(lista, id))
            cout << "Retirada com sucesso" << endl;
        else
            cout << "Erro ao retirar. Codigo nao encontrado." << endl;
        break;
    default:
        cout << "Opcao invalida!" << endl;
        break;
    }

}

void imprimirDadosFunc(NoLDE* no){
    if(no != nullptr){
        cout << "Funcionario encontrado!" << endl;
        cout << "Nome: " << no->func->nome << endl;
        cout << "CPF: " << no->func->cpf << endl;
        cout << "Matricula: " << no->func->matricula << endl;
        cout << "Salario: R$" << no->func->salario << endl;
        cout << "Departamento: " << no->func->depto->nome << endl;
        if(no->func->dep != nullptr){
            cout << "Dependentes: " << endl;
            LueDep* aux = no->func->dep;
            while(aux != nullptr){
                cout << "\t" << aux->dependente->id << " - " << aux->dependente->nome << " - " << aux->dependente->parentesco << endl;
                aux = aux->prox;
            }
        } else {
            cout << "Nenhum dependente cadastrado." << endl;
        }
    }
}

void pesquisar(Lde &lista){
    char op, opFunc;
    string cpf, nome;
    int codigo, id;

    cout << "Escolha uma opcao para inserir: " << endl;
    cout << "1 - Pesquisar Funcionario" << endl;
    cout << "2 - Pesquisar Departamento" << endl;
    cout << "3 - Pesquisar Dependente" << endl;

    cin >> op;

    switch (op)
    {
    case '1':
        cout << "Deseja pesquisar o usuario por CPF (1) ou nome (2)?" << endl;
        cin >> opFunc;
        switch (opFunc)
        {
        case '1':{
            cin.ignore();
            cout << "Digite o CPF: ";
            getline(cin, cpf);
            cout << endl;
            NoLDE* aux = pesquisarFuncionarioCPF(lista, cpf);

            imprimirDadosFunc(aux);
            break;
        }
        case '2':{
            cin.ignore();
            cout << "Digite o nome: ";
            getline(cin, nome);
            cout << endl;
            NoLDE* aux = pesquisarFuncionarioNome(lista, nome);

            imprimirDadosFunc(aux);
            break;
        }
        default:
            cout << "Opcao invalida!" << endl;
            break;
        }
        break;
    case '2':{
        cout << "Digite o codigo do Departamento: ";
        cin >> codigo;
        cout << endl;
        
        NoLDE* depart = pesquisarDepartamentoCodigo(lista, codigo);

        if(depart != nullptr){
            cout << "Departamento encontrado!" << endl;
            cout << "Codigo: " << depart->depart->codigo << endl;
            cout << "Nome: " << depart->depart->nome << endl;
        } else {
            cout << "Departamento nao encontrado!" << endl;
        }
        break;
    }
    case '3':{
        cout << "Digite o codigo do Dependente: ";
        cin >> id;
        cout << endl;
        
        NoLDE* dep = pesquisarDependenteID(lista, id);

        if(dep != nullptr){
            cout << "Dependente encontrado!" << endl;
            cout << "ID: " << dep->dep->id << endl;
            cout << "Nome: " << dep->dep->nome << endl;
            cout << "Parentesco: " << dep->dep->parentesco << endl;
            cout << "Funcionario: " << dep->dep->nomeFuncionario << endl;
        } else {
            cout << "Dependente nao encontrado!" << endl;
        }
        break;
    }
    default:
        cout << "Opcao invalida!" << endl;
        break;
    }
}

void mostrar(Lde &lista){
    char op, opFunc;
    bool dependentes;

    cout << "Escolha uma opcao para inserir: " << endl;
    cout << "1 - Mostrar Funcionarios" << endl;
    cout << "2 - Mostrar Departamentos" << endl;
    cout << "3 - Mostrar Dependentes" << endl;
    cout << "4 - Mostrar Tudo" << endl;

    cin >> op;

    switch (op)
    {
    case '1':
        cout << "\n--- Funcionarios ---\n";
        cout << "Deseja mostrar ordenado por nome (1) ou por CPF (2)? " << endl;
        cin >> opFunc;
        cout << "Deseja mostrar os dependentes dos funcionarios? (0 - Nao | 1 - Sim): ";
        cin >> dependentes;

        if(opFunc == '1'){
            mostrarFuncionarios(lista.raiz_func_nome, dependentes);
        } else if(opFunc == '2'){
            mostrarFuncionarios(lista.raiz_func_cpf, dependentes);
        } else {
            cout << "Opcao invalida!" << endl;
        }

        break;
    case '2':
        cout << "\n--- Departamentos ---\n";
        mostrarDepartamentos(lista.raiz_depart_cod);
        break;
    case '3':
        cout << "\n--- Dependentes ---\n";
        mostrarDependentes(lista.raiz_dep_id);
        break;
    case '4':
        cout << "\n--- Funcionarios ---\n";
        mostrarFuncionarios(lista.raiz_func_nome, false);
        cout << "\n--- Departamentos ---\n";
        mostrarDepartamentos(lista.raiz_depart_cod);
        cout << "\n--- Dependentes ---\n";
        mostrarDependentes(lista.raiz_dep_id);
        break;
    default:
        cout << "Opcao invalida!" << endl;
        break;
    }
}

void mostrarFuncDepart(Lde &lista){
    int codigo;
    cout << "Insira o codigo do departamento para ver os funcionarios: " << endl;
    cin >> codigo;

    NoLDE* depart = pesquisarDepartamentoCodigo(lista, codigo);

    if(depart == nullptr){
        cout << "Departamento nao encontrado!" << endl;
        return;
    }

    imprimirFuncDepart(depart->depart->codigo, lista.raiz_func_nome);
}

int main(){
    Lde lista;
    char op;

    inicializarLde(lista);

    do{
        cout << endl << "Menu:";
        cout << endl << "\t1. Inserir";
        cout << endl << "\t2. Remover";
        cout << endl << "\t3. Pesquisar";
        cout << endl << "\t4. Mostrar";
        cout << endl << "\t5. Mostrar Funcionarios de um Departamento";
        cout << endl << "\t0. Fim";
        cout << endl << "Opcao: ";
        cin >> op;

        switch(op){
            case '1':
                inserir(lista);
                break;
            case '2':
                remover(lista);
                break;
            case '3':
                pesquisar(lista);
                break;
            case '4':
                mostrar(lista);
                break;
            case '5':
                mostrarFuncDepart(lista);
                break;
            default:
                break;
        }

    }while( op != '0');

    liberarLde(lista);
}