#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

typedef pair<int, int> edge;

int n;
vector<edge> v;
vector<vector<edge>> g;
vector<int> heavy, sub, chain, pa, head, cost, dep, pos;
vector<int> t;

// La idea de este algoritmo es responder consultas dinámicas sobre caminos de un árbol,
// actualizar el peso de una arista (CHANGE) y encontrar la arista más pesada entre dos nodos (QUERY).
// Hacer un recorrido DFS por cada consulta tomaría O(N) y daría TLE, así que necesitamos
// responder ambas operaciones en O(log^2 N) usando un Segment Tree.
// El problema es que un Segment Tree trabaja sobre arreglos lineales y guarda valores en posiciones,
// no en aristas de un árbol. Para resolver esto usamos lo siguiente:
// Primero, bajar el peso de cada arista al nodo hijo (el más profundo de sus dos extremos), ya que
// en un árbol enraizado cada nodo (menos la raíz) tiene exactamente un padre.
// Segundo, Heavy-Light Decomposition (HLD): dividimos las aristas del árbol en "pesadas" (la que va hacia
// el hijo con el subárbol más grande) y "ligeras" (el resto). Al encadenar aristas pesadas
// consecutivas, cada cadena queda contigua en el arreglo base del Segment Tree (pos[k]),
// y cualquier camino entre dos nodos u y v atraviesa como máximo O(log N) cadenas distintas,
// porque cada vez que subimos por una arista ligera el tamaño del subárbol al menos se duplica.

// Implementación clásica de actualización puntual de Segment Tree:
// modifica el peso en la posición lineal 'x' y recalcula los máximos hacia la raíz en O(log N)
void update(int x, int val, int c = 1, int b = 1, int e = n) {
    if (b == e) {
        t[c] = val;
        return;
    }
    int m = (b + e) >> 1;
    int l = c << 1;
    int r = l + 1;
    if (x <= m) update(x, val, l, b, m);
    else update(x, val, r, m + 1, e);
    t[c] = max(t[l], t[r]);
}

// Consulta de máximo en rango [x, y] sobre el Segment Tree en O(log N)
int query(int x, int y, int c = 1, int b = 1, int e = n) {
    if (x <= b && e <= y) {
        return t[c];
    }
    if (y < b || e < x) return 0;
    int m = (b + e) >> 1;
    int l = c << 1;
    int r = l + 1;
    return max(query(x, y, l, b, m), query(x, y, r, m + 1, e));
}

// Primer recorrido en profundidad para enraizar el árbol, calcular tamaños de subárboles
// y decidir cuál es el hijo pesado (heavy[x]) de cada nodo
void dfs(int x, int par) {
    pa[x] = par;
    heavy[x] = -1;
    sub[x] = 1;
    for (const edge& k : g[x]) {
        int i = k.first;
        if (i == par) continue;

        // Bajamos el peso de la arista (x, i) al nodo hijo 'i'
        cost[i] = k.second;
        dep[i] = 1 + dep[x];

        dfs(i, x);
        sub[x] += sub[i];

        // Nos quedamos con el hijo que tenga el subárbol más grande como arista pesada
        if (heavy[x] == -1 || sub[heavy[x]] < sub[i]) {
            heavy[x] = i;
        }
    }
}

// Construye las cadenas pesadas y aplana el árbol asignando posiciones contiguas (pos[k])
// para poder consultarlo con el Segment Tree
void init() {
    dfs(1, 1);
    int num = 0;
    int position = 1;

    for (int i = 1; i <= n; i++) {
        // Si 'i' no es el hijo pesado de su padre (es la raíz o viene de una arista ligera),
        // entonces 'i' es la cabeza (inicio) de una nueva cadena pesada
        if (pa[i] == -1 || heavy[pa[i]] != i) {
            ++num;
            // Bajamos por toda la cadena pesada asignando posiciones consecutivas en el Segment Tree
            for (int k = i; k != -1; k = heavy[k]) {
                pos[k] = position++;
                update(pos[k], cost[k]);

                chain[k] = num;
                head[k] = i;
            }
        }
    }
}

// Responde el máximo en el camino entre 'u' y 'v_node' subiendo cadena por cadena
// hacia su Ancestro Común Más Bajo (LCA) en O(log^2 N)
int answer(int u, int v_node) {
    int ans = 0;

    // Mientras estén en cadenas distintas, hacemos subir al nodo cuya cabeza esté más profunda
    // para no pasarnos del LCA
    while (chain[u] != chain[v_node]) {
        if (dep[head[u]] > dep[head[v_node]]) swap(u, v_node);

        // Consultamos todo el tramo contiguo desde la cabeza de la cadena hasta v_node
        // (esto incluye la arista ligera que conecta head[v_node] con su padre, guardada en head[v_node])
        ans = max(ans, query(pos[head[v_node]], pos[v_node]));

        // Saltamos por la arista ligera hacia la siguiente cadena superior
        v_node = pa[head[v_node]];
    }

    // Cuando ambos nodos ya están en la misma cadena, el menos profundo ('u') es el LCA
    if (dep[u] > dep[v_node]) swap(u, v_node);

    // pos[u] guarda el peso de la arista que conecta a 'u' con su padre (fuera del camino),
    // así que debemos consultar desde el siguiente nodo de la cadena (heavy[u]) hasta v_node.
    // Validamos heavy[u] != -1 para evitar acceder a dep[-1] si u == v_node y es una hoja.
    if (heavy[u] != -1 && dep[heavy[u]] <= dep[v_node]) {
        ans = max(ans, query(pos[heavy[u]], pos[v_node]));
    }
    return ans;
}

int main() {

    int test;
    if (cin >> test) {
        while (test--) {
            cin >> n;

            // v guardará los extremos de las aristas en el orden de entrada (indexado desde 1)
            v.assign(1, edge(-1, -1));
            v.reserve(n);
            g.assign(n + 1, vector<edge>());
            
            // Reiniciamos dinámicamente todas las estructuras de HLD y el Segment Tree para este caso
            heavy.assign(n + 1, -1);
            sub.assign(n + 1, 0);
            chain.assign(n + 1, 0);
            pa.assign(n + 1, -1);
            head.assign(n + 1, 0);
            cost.assign(n + 1, 0);
            dep.assign(n + 1, 0);
            pos.assign(n + 1, 0);
            t.assign(4 * n + 1, 0);

            // Leemos las n - 1 aristas y armamos la lista de adyacencia del árbol
            for (int i = 1; i < n; i++) {
                int p, q, r;
                cin >> p >> q >> r;
                g[p].push_back(edge(q, r));
                g[q].push_back(edge(p, r));
                v.push_back(edge(p, q));
            }

            // Ejecutamos el DFS y construimos las cadenas de HLD + Segment Tree
            init();

            // Orientamos cada arista guardada en 'v' para que v[i].second sea siempre el nodo hijo
            // (donde realmente almacenamos el peso de esa arista)
            for (int i = 1; i < n; i++) {
                if (pa[v[i].first] == v[i].second) {
                    swap(v[i].first, v[i].second);
                }
            }

            // Procesamos las instrucciones hasta encontrar "DONE"
            string s;
            while (cin >> s && s[0] != 'D') {
                int x, y;
                cin >> x >> y;
                if (s[0] == 'Q') {
                    // QUERY x y: máximo peso en el camino entre x e y
                    cout << answer(x, y) << '\n';
                } else {
                    // CHANGE x y: actualizamos el peso de la x-ésima arista en la posición de su nodo hijo
                    update(pos[v[x].second], y);
                }
            }
        }
    }
    return 0;
}