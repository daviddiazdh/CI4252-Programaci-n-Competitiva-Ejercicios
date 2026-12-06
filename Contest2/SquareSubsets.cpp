#include <iostream>
#include <vector>

using namespace std;

int MOD = 1000000007;
int MAX_VAL = 70;
int NUM_PRIMES = 19;

// La idea de este algoritmo es contar cuántos subconjuntos no vacíos tienen un producto
// que sea cuadrado perfecto. Uno de los datos claves que usaremos es que un número 
// es cuadrado perfecto si y solo si en su factorización prima todos los exponentes son pares. 
// Como los valores van de 1 a 70, solo nos importan los 19 primos menores que 70, 
// así que cada número lo comprimimos en una máscara de 19 bits (está en mask[x])
// donde el bit 'i' vale 1 si el i-ésimo primo tiene exponente impar, y 0 si es par.
// Multiplicar dos números es literalmente hacer XOR (^) de sus máscaras de paridad, 
// pero probar todas las combinaciones tiene demasiada complejidad temporal, para evitar TLE 
// procesando n = 10^5 elementos uno por uno, agrupamos las repeticiones de cada
// valor x (1..70) y contamos de cuántas formas podemos elegir una cantidad par de copias (f[0][x],
// que aporta máscara 0) o una cantidad impar de copias (f[1][x], que aporta mask[x]).
// Finalmente, usamos DP con optimización de espacio (típico rolling array) para acumular
// las formas de lograr cada máscara XOR hasta llegar a la máscara 0, la tabla dp a usar
// es dp[u][mask] que representa la cantidad de subconjuntos del conjunto {1, 2, ..., u} 
// tal que su producto tenga como máscara a mask, la creamos incrementalmente y nos quedamos con
// dp[70][0] porque queremo la cantidad de subconjuntos del conjunto {1, 2, ..., 70} 
// tal que su producto tenga como máscara a 0 (todos los exponentes de la descomposición pares).

// Tipica implementación de revisión de un número primo de Discretas III
bool is_prime(int x) {
    if (x < 2) return false;
    for (int i = 2; i * i <= x; i++) {
        if (x % i == 0) return false;
    }
    return true;
}

// Precalcula la máscara de paridad prima de cada número entre 1 y 70
// y deja listo el caso base combinatorio en f
void precompute_masks(vector<int>& mask, vector<vector<long long>>& f) {
    // Antes de leer elementos (0 copias), hay 1 forma de elegir una
    // cantidad par (el subconjunto vacío) y 0 formas de elegir una cantidad impar
    for (int i = 0; i <= MAX_VAL; i++) {
        f[0][i] = 1;
    }

    // En este bucle hacemos la lógica la máscara, 
    // simplemente verificamos los primos que lo dividen
    // vamos haciendo un XOR porque si lo divide una vez, entonces
    // exponente impar, pero dos veces par y tres veces impar y así
    int prime_idx = 0;
    for (int p = 2; p <= MAX_VAL; p++) {
        if (!is_prime(p)) continue;

        for (int num = 1; num <= MAX_VAL; num++) {
            int temp = num;
            while (temp % p == 0) {
                temp = temp / p;
                mask[num] = mask[num] ^ (1 << prime_idx);
            }
        }
        prime_idx++;
    }
}


int main() {
    int n;
    cin >> n;

    // Va a contener la representación en máscara de todos los números hasta el 70
    vector<int> mask(MAX_VAL + 1, 0);

    // f[i][x] va a contener la cantidad de maneras escoger el número una cantidad
    // impar de veces si i = 1 y par de veces si i = 0
    vector<vector<long long>> f(2, vector<long long>(MAX_VAL + 1, 0));

    // Hacemos el precómputo de las máscaras y la matriz f
    precompute_masks(mask, f);

    // Leemos los elementos y actualizamos las combinaciones pares/impares incrementalmente,
    // al llegar una nueva copia de 'x', la cantidad de formas pares de tomar x es lo mismo
    // que tomar las anteriores pares y sumarles las anteriores impares incluyendo el nuevo elemento,
    // es decir, f[0][x] + f[1][x]. 
    // Lo mismo ocurre para la cantidad de formas impares de tomar x que es lo mismo
    // que tomar las anteriores impares y sumarles las anteriores pares incluyendo el nuevo elemento,
    // es decir, f[1][x] + f[0][x]; así que se puede usar la misma actualización para ambos.  
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        long long total_ways = (f[0][x] + f[1][x]) % MOD;
        f[0][x] = total_ways;
        f[1][x] = total_ways;
    }

    // Hacemos la programación dinámica con rolling array para contar las formas 
    // de obtener cada máscara
    int total_masks = 1 << NUM_PRIMES;

    //dp[u][mask] representa la cantidad de subconjuntos del conjunto {1, 2, ..., u} 
    // tal que su producto tenga como máscara a mask
    vector<vector<long long>> dp(2, vector<long long>(total_masks, 0));
    
    // Hay 1 sola forma de obtener máscara 0 antes de procesar ningún número (subconjunto vacío)
    dp[0][0] = 1;

    for (int val = 0; val <= MAX_VAL; val++) {
        // El rolling array 
        int cur = val % 2;
        int nxt = (val + 1) % 2;

        for (int msk = 0; msk < total_masks; msk++) {
            if (dp[cur][msk] == 0) continue;

            // Elegir una cantidad impar de copias de 'val' (cambia la máscara con XOR)
            dp[nxt][msk ^ mask[val]] += dp[cur][msk] * f[1][val];
            if (dp[nxt][msk ^ mask[val]] >= MOD) {
                dp[nxt][msk ^ mask[val]] %= MOD;
            }

            // Elegir una cantidad par de copias de 'val' (no altera la máscara)
            dp[nxt][msk] += dp[cur][msk] * f[0][val];
            if (dp[nxt][msk] >= MOD) {
                dp[nxt][msk] %= MOD;
            }
        }

        // Limpiamos la fila actual para no usar contenido anterior en la próxima iteración
        fill(dp[cur].begin(), dp[cur].end(), 0);
    }

    // Queremos quitar el subconjunto vacío por cuestión del enunciado
    // y asegurar un módulo positivo, por eso sumo MOD
    cout << (dp[1][0] - 1 + MOD) % MOD << endl;

    return 0;
}
