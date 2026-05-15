#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

// =======================
// PASO 1: ESTRUCTURAS
// =======================

struct NodoElemento {
    string valor;
    NodoElemento* izq;
    NodoElemento* der;
};

struct NodoConjunto {
    string nombre;
    NodoElemento* elementos;
    NodoConjunto* izq;
    NodoConjunto* der;
};

// =======================
// PROTOTIPOS (IMPORTANTE)
// =======================

NodoElemento* diferencia(NodoElemento* A, NodoElemento* B);
NodoElemento* resolverOperacion(string expr, NodoConjunto* conjuntos, NodoElemento* universo);

// =======================
// FUNCIONES BÁSICAS
// =======================

NodoElemento* insertarElemento(NodoElemento* raiz, string valor) {
    if (!raiz) {
        NodoElemento* nuevo = new NodoElemento();
        nuevo->valor = valor;
        nuevo->izq = nuevo->der = NULL;
        return nuevo;
    }

    if (valor < raiz->valor)
        raiz->izq = insertarElemento(raiz->izq, valor);
    else if (valor > raiz->valor)
        raiz->der = insertarElemento(raiz->der, valor);

    return raiz;
}

bool existe(NodoElemento* raiz, string valor) {
    if (!raiz) return false;
    if (raiz->valor == valor) return true;

    if (valor < raiz->valor)
        return existe(raiz->izq, valor);
    else
        return existe(raiz->der, valor);
}

NodoConjunto* insertarConjunto(NodoConjunto* raiz, string nombre) {
    if (!raiz) {
        NodoConjunto* nuevo = new NodoConjunto();
        nuevo->nombre = nombre;
        nuevo->elementos = NULL;
        nuevo->izq = nuevo->der = NULL;
        return nuevo;
    }

    if (nombre < raiz->nombre)
        raiz->izq = insertarConjunto(raiz->izq, nombre);
    else if (nombre > raiz->nombre)
        raiz->der = insertarConjunto(raiz->der, nombre);

    return raiz;
}

NodoConjunto* buscarConjunto(NodoConjunto* raiz, string nombre) {
    if (!raiz) return NULL;
    if (raiz->nombre == nombre) return raiz;

    if (nombre < raiz->nombre)
        return buscarConjunto(raiz->izq, nombre);
    else
        return buscarConjunto(raiz->der, nombre);
}

// 🔥 Ahora imprime en archivo
void inOrdenArchivo(NodoElemento* raiz, ofstream& salida) {
    if (!raiz) return;
    inOrdenArchivo(raiz->izq, salida);
    salida << raiz->valor << " ";
    inOrdenArchivo(raiz->der, salida);
}

// =======================
// OPERACIONES
// =======================

NodoElemento* copiar(NodoElemento* raiz) {
    if (!raiz) return NULL;

    NodoElemento* nuevo = new NodoElemento();
    nuevo->valor = raiz->valor;
    nuevo->izq = copiar(raiz->izq);
    nuevo->der = copiar(raiz->der);

    return nuevo;
}

NodoElemento* unionConjuntos(NodoElemento* A, NodoElemento* B) {
    if (!A) return copiar(B);

    NodoElemento* resultado = copiar(A);

    if (B) {
        if (!existe(resultado, B->valor))
            resultado = insertarElemento(resultado, B->valor);

        resultado = unionConjuntos(resultado, B->izq);
        resultado = unionConjuntos(resultado, B->der);
    }

    return resultado;
}

NodoElemento* interseccion(NodoElemento* A, NodoElemento* B) {
    if (!A || !B) return NULL;

    NodoElemento* resultado = NULL;

    if (existe(B, A->valor))
        resultado = insertarElemento(resultado, A->valor);

    resultado = unionConjuntos(resultado, interseccion(A->izq, B));
    resultado = unionConjuntos(resultado, interseccion(A->der, B));

    return resultado;
}

NodoElemento* diferencia(NodoElemento* A, NodoElemento* B) {
    if (!A) return NULL;

    NodoElemento* resultado = NULL;

    if (!existe(B, A->valor))
        resultado = insertarElemento(resultado, A->valor);

    resultado = unionConjuntos(resultado, diferencia(A->izq, B));
    resultado = unionConjuntos(resultado, diferencia(A->der, B));

    return resultado;
}

// =======================
// UTILIDADES
// =======================

string limpiar(string s) {
    string resultado = "";
    for (char c : s) {
        if (c != ' ' && c != '\t' && c != '\n')
            resultado += c;
    }
    return resultado;
}

NodoElemento* crearDesdeLista(string contenido) {
    NodoElemento* raiz = NULL;

    contenido = contenido.substr(1, contenido.size() - 2);

    stringstream ss(contenido);
    string item;

    while (getline(ss, item, ',')) {
        raiz = insertarElemento(raiz, item);
    }

    return raiz;
}

NodoElemento* resolverOperacion(string expr, NodoConjunto* conjuntos, NodoElemento* universo) {

    if (expr.find("+") != string::npos) {
        string a = expr.substr(0, expr.find("+"));
        string b = expr.substr(expr.find("+") + 1);

        NodoConjunto* A = buscarConjunto(conjuntos, a);
        NodoConjunto* B = buscarConjunto(conjuntos, b);

        if (!A || !B) return NULL;

        return unionConjuntos(A->elementos, B->elementos);
    }

    if (expr.find("*") != string::npos) {
        string a = expr.substr(0, expr.find("*"));
        string b = expr.substr(expr.find("*") + 1);

        NodoConjunto* A = buscarConjunto(conjuntos, a);
        NodoConjunto* B = buscarConjunto(conjuntos, b);

        if (!A || !B) return NULL;

        return interseccion(A->elementos, B->elementos);
    }

    if (expr.find("-") != string::npos) {
        string a = expr.substr(0, expr.find("-"));
        string b = expr.substr(expr.find("-") + 1);

        NodoConjunto* A = buscarConjunto(conjuntos, a);
        NodoConjunto* B = buscarConjunto(conjuntos, b);

        if (!A || !B) return NULL;

        return diferencia(A->elementos, B->elementos);
    }

    if (expr.find("#") != string::npos) {
        string a = expr.substr(0, expr.find("#"));
        string b = expr.substr(expr.find("#") + 1);

        NodoConjunto* A = buscarConjunto(conjuntos, a);
        NodoConjunto* B = buscarConjunto(conjuntos, b);

        if (!A || !B) return NULL;

        NodoElemento* diffAB = diferencia(A->elementos, B->elementos);
        NodoElemento* diffBA = diferencia(B->elementos, A->elementos);

        return unionConjuntos(diffAB, diffBA);
    }

    if (expr[0] == '~') {
        string a = expr.substr(1);

        NodoConjunto* A = buscarConjunto(conjuntos, a);

        if (!A) return NULL;

        return diferencia(universo, A->elementos);
    }

    return NULL;
}

// =======================
// PROCESAR ARCHIVO
// =======================

void procesarArchivo(string nombreArchivo) {

    ifstream archivo(nombreArchivo);
    ofstream salida(nombreArchivo.substr(0, nombreArchivo.find(".")) + ".OUT");

    NodoConjunto* conjuntos = NULL;
    NodoElemento* universo = NULL;
    string linea;

    while (getline(archivo, linea)) {

        size_t comment = linea.find("#");
        if (comment != string::npos) linea = linea.substr(0, comment);
        linea = limpiar(linea);
        if (linea == "") continue;

        int pos = linea.find("=");

        string nombre = linea.substr(0, pos);
        string expr = linea.substr(pos + 1);

        conjuntos = insertarConjunto(conjuntos, nombre);
        NodoConjunto* actual = buscarConjunto(conjuntos, nombre);

        if (expr[0] == '{') {
            actual->elementos = crearDesdeLista(expr);
        } else {
            actual->elementos = resolverOperacion(expr, conjuntos, universo);
        }

        universo = unionConjuntos(universo, actual->elementos);

        salida << nombre << ": ";
        inOrdenArchivo(actual->elementos, salida);
        salida << endl;
    }

    archivo.close();
    salida.close();
}

// =======================
// MAIN
// =======================

int main() {

    procesarArchivo("entrada.txt");

    cout << "Archivo procesado correctamente ✅" << endl;

    return 0;
}