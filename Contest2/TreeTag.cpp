#include <iostream>
#include <vector>
using namespace std;

// La idea de este algoritmo es simplemente determinar si Alice
// puede tomar una posición donde Bob quede acorralado, para ello defino
// unas variables que son clave para la decisión, la distancia entre Alice y Bob
// (distAB) y la distancia del camino más largo entre cualquier par de nodos (longest_path).
// Por un lado, es trivial darse cuenta de que, como Alice tiene el primer turno, entonces
// si la distancia entre A y B es menor que da, Alice se come a Bob a la primera.

// En el caso de que esto no ocurra, resulta que se da otra situación crucial, si Alice 
// consigue posicionarse en el centro del camino más largo de modo que se encuentra a 2 * da o menos
// de los dos extremos, entonces Alice ganó, porque Bob no tiene donde ubicarse de modo que Alice
// no se lo coma, esto es cuando longest_path <= 2 * da.

// Bob siempre va a quedar en situaciones de acorralamiento, donde Alice se ubica a una distancia
// de da para capturarlo, si Bob no es capaz de saltar a Alice y quedar a una distancia mayor que da
// de ella, entonces pierde porque en el siguiente movimiento Alice se lo come, esto es cuando db <= 2 * da.

// En el resto de casos que quedan, es decir, Alice no gana en el primer movimiento, Alice no consigue
// ubicarse en el centro del camino más largo de modo que los extremos estén a 2 * da o menos y 
// Bob siempre es capaz de saltarla, entonces Bob va a evitar a Alice hasta los 10^100 movimientos y gana.

// Variable de distancia entre A y B
int distAB;

// Camino más largo entre cualquier par de nodos
int longest_path = 0;

// Hace el recorrido de A a B, no solo registra la distancia de A a B, sino también la longitud del 
// camino más largo.
int dfs(int node, int parent, int depth, int b, vector<vector<int>>& graph) {
    int best_path = 0, second_best_path = 0;

    if(node == b){
        distAB = depth;
    }

    for(int v : graph[node]) {
        // Evitar recorrer el padre de nuevo
        if(v != parent){
            // Llamamos al DFS recursivamente, y obtenemos la profundidad
            // desde v hasta la hoja más distante
            int max_depth = dfs(v, node, depth + 1, b, graph);
            if(max_depth > best_path) {
                second_best_path = best_path; 
                best_path = max_depth;
            } else if(max_depth > second_best_path){
                second_best_path = max_depth;        
            }
        } 
    }

    // El camino más largo que pasa por v es el de su mejor camino 
    // más el de su segundo mejor camino
    longest_path = max(longest_path, best_path + second_best_path);
    return 1 + best_path;
}

int main(){

    int t;
    cin >> t;

    while(t > 0){
        int n;
        int a, b;
        int da, db;
        longest_path = 0;

        cin >> n >> a >> b >> da >> db;

        // Guardamos el grafo como un vectores de vectores, 
        // donde cada graph[i] contiene los vecinos del nodo i
        vector<vector<int>> graph(n);
        for(int i = 0; i < n - 1; i++){
            int v, w;
            cin >> v >> w;
            graph[v - 1].push_back(w - 1);
            graph[w - 1].push_back(v - 1);
        } 

        dfs(a - 1, -1, 0, b - 1, graph);

        if(distAB <= da){
            cout << "Alice" << endl;
        } else if (longest_path <= 2 * da){
            cout << "Alice" << endl;
        } else if (db <= 2 * da){
            cout << "Alice" << endl;
        } else {
            cout << "Bob" << endl;
        }

        t--;
    }

    return 0;

}
