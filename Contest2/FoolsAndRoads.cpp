#include <iostream>
#include <vector>
#include <utility>

using namespace std;
const int LOG = 20;

// La idea de este algoritmo es calcular la cantidad de veces que pasan los pelaos por
// aristas, para ello, se podría fácilmente ir sumando 1 por cada arista atravesada en los
// recorridos de los mismos, pero eso puede provocar un TLE porque si imaginamos un árbol
// totalmente desbalanceado, donde tengamos a todos los nodos en una línea, y los recorridos
// de los pelaos pasen por todos los nodos, entonces explota. Por lo tanto, la idea es simplemente
// etiquetar los extremos de un recorrido con un +1, calcular el LCA y etiquetarlo con -2, 
// esto para que en un recorrido futuro se suba ambas ramas hacia el LCA acumulando los valores 
// en los extremos hasta llegar al LCA para construir los pesos de los caminos solo al final.
// Por ejemplo, suponemos que tenemos a y b como extremos de un recorrido y l es LCA(a,b), algo así
//                                           l (-2)
//                                         /   \
//                                       ...   ...
//                                       /       \
//                                      u         v
//                                     /           \
//                                   a (+1)        b (+1)
// Cuando vayamos a reconstruir el árbol, lo que hacemos es sumar para arriba los +1 y el -2 asegura
// cancelarlos para no propagar a un lado incorrecto
//                                           l (-2 + 1 + 1 = 0)
//                                         /   \
//                                       ...   ...
//                                       /       \
//                                    u (+1)     v (+1)
//                                     /           \
//                                   a (+1)        b (+1)
// Así, colocar cualquier el recorrido de un pelao toma el tiempo que tarda el cálculo de LCA y ahí
// está el otro problema, que un LCA regular va subiendo de padre en padre hasta conseguir el LCA de
// a y b, pero eso también provocaría un TLE porque habría que subir muchos pasos, para eso usamos 
// el binary jumping, que es literalmente pegar brincos para arriba de tamaños que son potencias de 2,
// para ello, calculamos una tabla DP (up), donde up[u][i] significa el nodo en el que caigo si brinco
// desde u 2^i pasos para arriba. Es lógico que up[0][0] = 0, porque subir 1 paso desde la raíz te deja 
// en la raíz. Mas aun, la actualización viene dado por up[u][i] = up[up[u][i-1]][i-1] porque pegar un brinco
// de 2^i es lo mismo que pegar dos brincos de 2^(i-1), o sea, doy un brinco y de ahí otro igual.
// Con esta información llenamos la tabla y tenemos los saltos precalculados para hacer el LCA en O(N * log N).
// Y eso es todo o_O


// Llena la tabla de la programación dinámica llamada 'up' y así precalculamos las profundidades 
// para chetar los saltos de subida
void binary_jumping(int u, int p, int d, const vector<vector<int>>& graph, vector<int>& depth, vector<vector<int>>& up) {
    depth[u] = d;
    up[u][0] = p;
    
    for (int i = 1; i < LOG; i++) {
        up[u][i] = up[up[u][i - 1]][i - 1];
    }
    
    for (int v : graph[u]) {
        if (v == p) continue;
        binary_jumping(v, u, d + 1, graph, depth, up);
    }
}

// Encuentra el Ancestro Común Más Bajo (el LCA)
int lca(int a, int b, const vector<int>& depth, const vector<vector<int>>& up) {
    // Aseguramos que 'b' sea siempre el nodo más profundo
    if (depth[a] > depth[b]) {
        swap(a, b);
    }

    // Calculamos cuánto hace falta subir para nivelar los nodos y
    int k = depth[b] - depth[a];

    // Subimos 'b' hasta igualar la profundidad de 'a', 
    // para que puedan subir juntitos (ay, como antes)
    for (int i = LOG - 1; i >= 0; i--) {
        if (k >= (1 << i)) {
            b = up[b][i];
            k -= (1 << i);
        }
    }

    // Si son el mismo nodo, estamos listos, no hace falta hacer nada
    if (a == b) {
        return a;
    }

    // Subimos tanto a 'a' como a 'b' hasta llegar al nodo que está justo antes del LCA
    for (int i = LOG - 1; i >= 0; i--) {
        if (up[a][i] != up[b][i]) {
            a = up[a][i];
            b = up[b][i];
        }
    }

    // Subimos uno para devolver el padre inmediato, o sea, el LCA
    return up[a][0];
}

// Recorrido DFS de las hojas hasta la raíz para calcular totalmente los pesos de cada 
// uno de las aristas, aprovechando los valores que se dejaron en los extremos de los 
// caminos de los pelaos (fools), en los extremos +1 y en el LCA el -2 para que la arista
// de arriba del LCA no se le sume nada.
void set_edge_weights(int u, int p, const vector<vector<int>>& graph, vector<long long>& ans, vector<long long>& edge_ans) {
    for (int v : graph[u]) {
        // No irse pa' trá
        if (v == p) continue;
        
        // Llamada tipo DFS
        set_edge_weights(v, u, graph, ans, edge_ans);
        // Los valores de los hijos se los pasamos a los padres, 
        // para propagar los valores extremos de los pelaos
        ans[u] += ans[v];
        // El peso de una arista (u, v) es el valor del nodo hijo de la relación
        edge_ans[v] = ans[v];
    }
}

int main() {
    int n;
    cin >> n;

    vector<vector<int>> graph(n);
    vector<pair<int, int>> edges;
    vector<int> depth(n, 0);
    vector<vector<int>> up(n, vector<int>(LOG, 0));
    vector<long long> ans(n, 0);
    vector<long long> edge_ans(n, 0);

    // Creamos el grafo como un arreglo de arreglos y las aristas por otro lado
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        graph[u].push_back(v);
        graph[v].push_back(u);
        edges.push_back({u, v});
    }

    // Preparamos la DP para pegar los brincos chetados para arriba
    binary_jumping(0, 0, 0, graph, depth, up);

    int k;
    cin >> k;
    for (int i = 0; i < k; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        
        // Por cada camino de los pelaos, dejamos un +1 en los extremos
        // y un -2 en el LCA, como ya fue explicado arriba
        int p = lca(a, b, depth, up);
        ans[a] += 1;
        ans[b] += 1;
        ans[p] -= 2;
    }

    // Hacemos el recorrido DFS que calcula los pesos reales de cada arista
    set_edge_weights(0, 0, graph, ans, edge_ans);

    // Imprimimos las respuestas en el orden original dado
    for (int i = 0; i < n - 1; i++) {
        int u = edges[i].first;
        int v = edges[i].second;
        
        // Recordando que el nodo más profundo es el hijo, 
        // y ese guarda el conteo de la carretera que tiene justo encima
        if (depth[u] > depth[v]) {
            cout << edge_ans[u] << " ";
        } else {
            cout << edge_ans[v] << " ";
        }
    }
    cout << endl;
    
    return 0;
}
