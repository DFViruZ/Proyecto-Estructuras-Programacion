#include "Solucionador.hpp"

#include <algorithm>
#include <climits>
#include <functional>
#include <queue>
#include <stack>
#include <unordered_map>

using namespace std;

int Solucionador::explorar(const Tablero& inicio, const Tablero& meta, int alturaMaxima,
                           int limiteNodos, vector<Nodo>& arbol, bool& limiteAlcanzado,
                           int& expandidos) const {
    arbol.clear();
    limiteAlcanzado = false;
    expandidos = 0;

    const vector<int> posicionesMeta = meta.obtenerPosicionesPorPieza();
    // Tabla hash: configuración -> menor costo g con el que se ha llegado a ella.
    unordered_map<uint64_t, int> mejorCosto;
    // Cola de prioridad configurada como Min-Heap.
    priority_queue<EntradaCola, vector<EntradaCola>, greater<EntradaCola>> cola;

    arbol.emplace_back(inicio, 0, inicio.calcularManhattan(posicionesMeta), -1, -1);
    mejorCosto[inicio.obtenerClave()] = 0;
    cola.push(EntradaCola{arbol[0].costoF(), 0, 0});

    while (!cola.empty()) {
        const EntradaCola actual = cola.top();
        cola.pop();

        const Tablero tableroActual = arbol[actual.indice].tablero;
        const int costoActual = arbol[actual.indice].costoG;

        // Entrada vieja: ya se encontró un camino más corto a este estado.
        if (costoActual > mejorCosto[tableroActual.obtenerClave()]) continue;
        if (tableroActual == meta) return actual.indice;
        if (costoActual >= alturaMaxima) continue;  // altura controlada del árbol
        if (expandidos >= limiteNodos) {
            limiteAlcanzado = true;
            break;
        }
        ++expandidos;

        // Expansión: un sucesor por cada pieza que puede deslizarse al vacío.
        for (int posicion : tableroActual.obtenerPosicionesMovibles()) {
            Tablero hijo = tableroActual;
            hijo.mover(posicion);
            const int costoHijo = costoActual + 1;
            const uint64_t clave = hijo.obtenerClave();
            auto encontrado = mejorCosto.find(clave);
            if (encontrado != mejorCosto.end() && encontrado->second <= costoHijo) continue;
            mejorCosto[clave] = costoHijo;
            arbol.emplace_back(hijo, costoHijo, hijo.calcularManhattan(posicionesMeta),
                               actual.indice, posicion);
            const int indiceNuevo = static_cast<int>(arbol.size()) - 1;
            cola.push(EntradaCola{arbol[indiceNuevo].costoF(), costoHijo, indiceNuevo});
        }
    }
    return -1;
}

ResultadoBusqueda Solucionador::resolver(const Tablero& inicio, const Tablero& meta) const {
    ResultadoBusqueda resultado;
    if (inicio.obtenerTamano() != meta.obtenerTamano() || !inicio.esAlcanzableDesde(meta)) {
        return resultado;  // sin solución posible
    }

    vector<Nodo> arbol;
    const int indiceMeta = explorar(inicio, meta, INT_MAX, LIMITE_NODOS_SOLUCION, arbol,
                                    resultado.limiteAlcanzado, resultado.nodosExpandidos);
    if (indiceMeta < 0) return resultado;

    // Se recorre de la meta hacia la raíz apilando, y al desapilar queda en orden.
    stack<int> pila;
    for (int i = indiceMeta; i != -1; i = arbol[i].indicePadre) pila.push(i);
    while (!pila.empty()) {
        const Nodo& nodo = arbol[pila.top()];
        pila.pop();
        resultado.ruta.push_back(nodo.tablero);
        if (nodo.piezaMovida >= 0) resultado.movimientos.push_back(nodo.piezaMovida);
    }
    resultado.encontrado = true;
    return resultado;
}

int Solucionador::sugerirMovimiento(const Tablero& actual, const Tablero& meta,
                                    int alturaMaxima) const {
    if (actual == meta || actual.obtenerTamano() != meta.obtenerTamano() ||
        !actual.esAlcanzableDesde(meta)) {
        return -1;
    }

    vector<Nodo> arbol;
    bool limiteAlcanzado = false;
    int expandidos = 0;
    int indiceElegido = explorar(actual, meta, alturaMaxima, LIMITE_NODOS_SUGERENCIA, arbol,
                                 limiteAlcanzado, expandidos);

    if (indiceElegido < 0) {
        // No se llegó a la meta: entre los nodos más profundos se elige el de menor f.
        int alturaAlcanzada = 0;
        for (const Nodo& nodo : arbol) alturaAlcanzada = max(alturaAlcanzada, nodo.costoG);
        for (size_t i = 1; i < arbol.size(); ++i) {
            if (arbol[i].costoG != alturaAlcanzada) continue;
            if (indiceElegido < 0 || arbol[i].costoF() < arbol[indiceElegido].costoF()) {
                indiceElegido = static_cast<int>(i);
            }
        }
    }
    if (indiceElegido <= 0) return -1;

    // La jugada sugerida es el hijo de la raíz que lleva al nodo elegido.
    while (arbol[indiceElegido].indicePadre != 0) indiceElegido = arbol[indiceElegido].indicePadre;
    return arbol[indiceElegido].piezaMovida;
}
