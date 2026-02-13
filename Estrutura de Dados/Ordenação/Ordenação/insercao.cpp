#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <math.h>
using namespace std;

#define TAM 15

void preencher_aleatorio(int v[], int tam, int limite){
    for(int i=0; i<tam; i++ ){
        v[i] = rand() % limite;
    }
}

void mostrar(int v[], int tam){
    for(int i=0; i<tam; i++ ){
        cout << v[i] << " ";
    }
}

void insertionSort(int v[], int tam){
    for( int j=1; j<=tam-1; j++ ){
        int chave = v[j];
        int i = j -1;
        while( i>=0 && v[i] > chave ){
            v[i+1] = v[i];
            i--;
        }
        v[i+1] = chave;
    }
}

void Shell (int vet[], int inicio, int inc, int tam){
    int i, j, k, chave;
    bool achei;

    for( i=inicio+inc; i<=tam-1; i+=inc ){
        j = inicio;
        achei = false;
        while( j<i && !achei ){
            if( vet[i] < vet[j] )
                achei = true;
            else
                j += inc;
        }
        if( achei ){
            chave = vet[i];
            k = i - inc;
            while( k > j-inc ){
                vet[k+inc] = vet[k];
                k = k - inc;
            }
            vet[j] = chave;
        }
    }
}

void shellSort(int v[], int tam, int np){
    for( int i=np; i>=0; i-- ){
        int inc = pow(2,i);
        for( int j=0; j<=inc; j++ ){
            Shell( v, j, inc, tam);
        }
    }
}

int main(){
    srand(time(NULL));

    int vetorA[TAM], vetorB[TAM];

    preencher_aleatorio(vetorA, TAM, 100);
    preencher_aleatorio(vetorB, TAM, 100);

    cout << "Vetor A: ";
    mostrar(vetorA, TAM);
    insertionSort(vetorA, TAM);
    cout << endl << "InsertionSort: ";
    mostrar(vetorA, TAM);
    cout << endl;

    cout << "Vetor B: ";
    mostrar(vetorB, TAM);
    shellSort(vetorB, TAM, 2);
    cout << endl << "ShellSort: ";
    mostrar(vetorB, TAM);
    cout << endl;
}
