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

void bubbleSort(int vet[], int tam){

    bool troca = true;
    int lim = tam-1;
    int k;
    while(troca){
        troca = false;

        for(int i = 0; i <= lim-1; i++){
            if(vet[i] > vet[i+1]){
                int temp = vet[i];
                vet[i] = vet[i+1];
                vet[i+1] = temp;
                k = i;
                troca = true;
            }
        }
        lim = k;
    }
}

void quickSort(int v[], int esq, int dir){
    int x, i, j, aux;

    i = esq;
    j = dir;
    x = v[(i+j)/2];

    do{
        while(x > v[i]){
            i++;
        }
        while(x < v[j]){
            j--;
        }

        if(i <= j){
            aux = v[i];
            v[i] = v[j];
            v[j] = aux;
            i++;
            j--;
        }
    }while(i <= j);

    if(esq < j){
        quickSort(v, esq, j);
    }
    if(dir > i){
        quickSort(v, i, dir);
    }
}

int main(){
    srand(time(NULL));

    int vetorA[TAM], vetorB[TAM];

    preencher_aleatorio(vetorA, TAM, 100);
    preencher_aleatorio(vetorB, TAM, 100);

    cout << "Vetor A: ";
    mostrar(vetorA, TAM);
    bubbleSort(vetorA, TAM);
    cout << endl << "InsertionSort: ";
    mostrar(vetorA, TAM);
    cout << endl;

    cout << "Vetor B: ";
    mostrar(vetorB, TAM);
    quickSort(vetorB, 0, TAM-1);
    cout << endl << "ShellSort: ";
    mostrar(vetorB, TAM);
    cout << endl;
}
