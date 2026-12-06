#include <iostream>
#include <vector>
using namespace std;

// Esta implementación usa Union Find o Conjuntos Disjuntos, 
// desde un principio vi la posibilidad de hacer simplemente la 
// implementación de componentes conexas, pero quería practicar hacerlo
// con Union Find que siempre me ha parecido un recurso sencillo 
// de implementar y rápido en ejecución, sobre todo a la hora de unir 
// las particiones. 
// Básicamente, registro las coordenadas de cada punto y los registro 
// como una partición de un solo elemento a cada uno, es decir, dados
// los puntos p1, p2, p3, ..., pn; al principio creo las particiones
//           [p1]   [p2]   [p3]  ...   [pn]
// Luego, itero sobre todos los pares de puntos posibles (n(n-1)/2), y
// si alguno coincide en alguna coordenada, los junto en la misma partición,
// la partición representa las coordenadas que se pueden alcanzar en una 
// sola dirección por el pana del skate, lo bueno es que juntarlos es rápido
// usando unite porque simplemente hace que el padre de i ahora sea el padre de j,
// como comparten mismo representante, entonces están en la misma partición.
// Al unir, reduzco la cantidad de particiones o componentes conexas, y la cantidad
// de puntos que hay que agregar son simplemente la cantidad de componentes conexas 
// menos una, porque para unir k componentes conexas, requieres k - 1 aristas de conexión.

// Busca el representante de un nodo en el árbol virtual por así decirlo, porque
// es un arreglo nada más.
int find(int i, vector<int>& parent) {
    if (parent[i] == i) return i;
    return parent[i] = find(parent[i], parent);
}

// Para unir i con j simplemente hacemos que el representante de i sea el 
// representante de j y reducimos las componentes conexas
void unite(int i, int j, vector<int>& parent, int &components) {
    int root_i = find(i, parent);
    int root_j = find(j, parent);
    if (root_i == root_j) {
        return;
    }
    parent[root_i] = root_j;
    components--;           
}

int main(){
    long long n;
    cin >> n;
    vector<pair<int, int>> pts(n);

    // Registro las coordenadas de todos los puntos
    for (int i = 0; i < n; ++i) {
        cin >> pts[i].first >> pts[i].second;
    }

    // Creo las variables de inicialización de el propio Union Find, 
    // incluyendo el hecho de que cada nodo es su propio representante
    vector<int> parent(n);
    int components = n;
    for(int i = 0; i < n; ++i){
        parent[i] = i;
    }

    // Itero por cada par de puntos para ver si hay que unirlos, y si sí, los uno
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (pts[i].first == pts[j].first || pts[i].second == pts[j].second) {
                unite(i, j, parent, components);
            }
        }
    }

    cout << components - 1 << endl;
    return 0;
}
