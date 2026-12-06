#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// La idea de este algoritmo es primero identificar el mid, 
// después cuenta cuántos elementos son iguales a mid, eso es un bloque, 
// para que mid pueda subir un valor, todos los elementos iguales a él 
// deben también subir un valor, dado que si tenemos un arreglo de la forma
//                 [x0, ..., mid, x_mid, x_mid1, x_mid2, ..., x_n]
// donde mid = x_mid = x_mid1 = x_mid2, si aumentamos mid en 1 (mid + 1), 
// la mediana no aumenta porque obtenemos el arreglo
//               [x0, ..., x_mid, x_mid1, x_mid2, mid + 1, ..., x_n]
// con mediana igual a mid, como antes, solo al sumar 1 a mid y todos los x_mid, 
// aumentamos la mediana en 1.
// Esto se repite iterativamente, llevando un puntero para no tener que mirar el
// bloque desde mid otra vez, sino desde el último elemento del bloque, así conseguimos
// actualizar el bloque con los nuevos valores que son iguales.

int main(){

    // Inicialización de variables
    long long n;
    long long k;
    cin >> n >> k;
    vector<long long> a;

    // mid apunta a la mediana
    long long mid = n / 2;
    long long copy_n = n;
    while(copy_n > 0){
        long long v;  
        cin >> v;
        a.push_back(v);
        copy_n--;
    }

    // Ordenamos el arreglo
    sort(a.begin(), a.end());

    // Usamos un puntero que se actualizará de forma incremental
    long long ptr = mid;

    // El representante del bloque actual, viene de boss (por la cara)
    long long bs;

    // Este es el que tal, el que vamos a responder.
    long long max = a[ptr];
    
    // Cantidad de elementos en el bloque actual al que pertenece bs
    long long n_block = 1;

    while(ptr < n && k >= 0){
        bs = a[ptr];
        // Contamos los valores repetidos desde mid para adelante y actualizamos el puntero
        while(ptr < n - 1 && a[ptr] == a[ptr + 1]){
            n_block++;
            ptr++;
        }
        ptr++;

        // No hemos recorrido todo el arreglo
        if(ptr < n){

            // Intentamos actualizar hasta el próximo bloque
            long long new_k = k - (a[ptr] - bs) * n_block;
            if(new_k >= 0){
                max = a[ptr];
                k = new_k;
            
            // Si no se pudo llegar al próximo bloque, entonces actualizamos 
            // lo que se puede
            } else {
                long long term = k / n_block;
                max += term;
                k = -1;
            }
        // Ya llegamos al final del arreglo
        } else {
            // Actualizamos lo que nos deje el k según el tamaño 
            // del bloque al que pertenece mid
            long long term = k / n_block;
            max += term;
            k = -1;
        }
        n_block++;
    }
    
    cout << max;
    return 0;

}
