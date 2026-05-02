#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cctype>
#include <cmath>

using namespace std;

struct nodochar {
    char dato;
    nodochar *siguiente;
};

struct nododouble {
    double dato;
    nododouble *siguiente;
};

void push_char(nodochar **pila, char dato);
char pop_char(nodochar **pila);
char cima_char(nodochar *pila);
bool pila_char_vacia(nodochar *pila);
void liberar_char(nodochar **pila);

void push_double(nododouble **pila, double dato);
double pop_double(nododouble **pila);
double cima_double(nododouble *pila);
bool pila_double_vacia(nododouble *pila);
void liberar_double(nododouble **pila);

bool es_operador(char c);
int prioridad(char c);
bool derecha(char c);
bool infijo_a_postfijo(const string &infijo, string &postfijo);
bool resolver_postfijo(const string &postfijo, double &resultado);
bool aplicar_operacion(double a, double b, char op, double &resultado);

int main() {
    string infijo;
    string postfijo;
    double resultado;

    cout << "ingrese una operacion en notacion infija" << endl;
    cout << "ejemplo: (3+5)*2-4/2" << endl;
    cout << "operacion: ";
    getline(cin, infijo);

    if (!infijo_a_postfijo(infijo, postfijo)) {
        cout << "error: la operacion no es valida" << endl;
        return 1;
    }

    cout << endl;
    cout << "notacion postfija: " << postfijo << endl;

    if (!resolver_postfijo(postfijo, resultado)) {
        cout << "error: no se pudo resolver la operacion" << endl;
        return 1;
    }

    cout << fixed << setprecision(4);
    cout << "resultado: " << resultado << endl;

    return 0;
}

void push_char(nodochar **pila, char dato) {
    nodochar *nuevo = new nodochar;
    nuevo->dato = dato;
    nuevo->siguiente = *pila;
    *pila = nuevo;
}

char pop_char(nodochar **pila) {
    if (*pila == NULL) {
        return '\0';
    }

    nodochar *aux = *pila;
    char dato = aux->dato;
    *pila = aux->siguiente;
    delete aux;
    return dato;
}

char cima_char(nodochar *pila) {
    if (pila == NULL) {
        return '\0';
    }

    return pila->dato;
}

bool pila_char_vacia(nodochar *pila) {
    return pila == NULL;
}

void liberar_char(nodochar **pila) {
    while (!pila_char_vacia(*pila)) {
        pop_char(pila);
    }
}

void push_double(nododouble **pila, double dato) {
    nododouble *nuevo = new nododouble;
    nuevo->dato = dato;
    nuevo->siguiente = *pila;
    *pila = nuevo;
}

double pop_double(nododouble **pila) {
    if (*pila == NULL) {
        return 0;
    }

    nododouble *aux = *pila;
    double dato = aux->dato;
    *pila = aux->siguiente;
    delete aux;
    return dato;
}

double cima_double(nododouble *pila) {
    if (pila == NULL) {
        return 0;
    }

    return pila->dato;
}

bool pila_double_vacia(nododouble *pila) {
    return pila == NULL;
}

void liberar_double(nododouble **pila) {
    while (!pila_double_vacia(*pila)) {
        pop_double(pila);
    }
}

bool es_operador(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int prioridad(char c) {
    if (c == '^') {
        return 3;
    }

    if (c == '*' || c == '/') {
        return 2;
    }

    if (c == '+' || c == '-') {
        return 1;
    }

    return 0;
}

bool derecha(char c) {
    return c == '^';
}

bool infijo_a_postfijo(const string &infijo, string &postfijo) {
    nodochar *operadores = NULL;
    bool espera_numero = true;
    size_t i = 0;

    postfijo = "";

    while (i < infijo.length()) {
        char c = infijo[i];

        if (isspace((unsigned char)c)) {
            i++;
            continue;
        }

        bool signo_numero = (c == '-' || c == '+') &&
                            espera_numero &&
                            i + 1 < infijo.length() &&
                            (isdigit((unsigned char)infijo[i + 1]) || infijo[i + 1] == '.');

        if (isdigit((unsigned char)c) || c == '.' || signo_numero) {
            size_t inicio = i;
            bool punto = false;
            bool digito = false;

            if (infijo[i] == '-' || infijo[i] == '+') {
                i++;
            }

            while (i < infijo.length() &&
                   (isdigit((unsigned char)infijo[i]) || infijo[i] == '.')) {
                if (infijo[i] == '.') {
                    if (punto) {
                        liberar_char(&operadores);
                        return false;
                    }
                    punto = true;
                } else {
                    digito = true;
                }
                i++;
            }

            if (!digito) {
                liberar_char(&operadores);
                return false;
            }

            postfijo += infijo.substr(inicio, i - inicio);
            postfijo += " ";
            espera_numero = false;
            continue;
        }

        if (c == '(') {
            push_char(&operadores, c);
            espera_numero = true;
            i++;
            continue;
        }

        if (c == ')') {
            bool encontro_parentesis = false;

            while (!pila_char_vacia(operadores)) {
                char op = pop_char(&operadores);

                if (op == '(') {
                    encontro_parentesis = true;
                    break;
                }

                postfijo += op;
                postfijo += " ";
            }

            if (!encontro_parentesis) {
                liberar_char(&operadores);
                return false;
            }

            espera_numero = false;
            i++;
            continue;
        }

        if (es_operador(c)) {
            if (espera_numero) {
                if (c == '-' && i + 1 < infijo.length() && infijo[i + 1] == '(') {
                    postfijo += "0 ";
                } else {
                    liberar_char(&operadores);
                    return false;
                }
            }

            while (!pila_char_vacia(operadores) &&
                   es_operador(cima_char(operadores)) &&
                   (prioridad(cima_char(operadores)) > prioridad(c) ||
                    (prioridad(cima_char(operadores)) == prioridad(c) && !derecha(c)))) {
                postfijo += pop_char(&operadores);
                postfijo += " ";
            }

            push_char(&operadores, c);
            espera_numero = true;
            i++;
            continue;
        }

        liberar_char(&operadores);
        return false;
    }

    if (espera_numero) {
        liberar_char(&operadores);
        return false;
    }

    while (!pila_char_vacia(operadores)) {
        char op = pop_char(&operadores);

        if (op == '(' || op == ')') {
            liberar_char(&operadores);
            return false;
        }

        postfijo += op;
        postfijo += " ";
    }

    return true;
}

bool resolver_postfijo(const string &postfijo, double &resultado) {
    nododouble *valores = NULL;
    stringstream flujo(postfijo);
    string token;

    while (flujo >> token) {
        if (token.length() == 1 && es_operador(token[0])) {
            if (pila_double_vacia(valores)) {
                liberar_double(&valores);
                return false;
            }
            double b = pop_double(&valores);

            if (pila_double_vacia(valores)) {
                liberar_double(&valores);
                return false;
            }
            double a = pop_double(&valores);
            double parcial;

            if (!aplicar_operacion(a, b, token[0], parcial)) {
                liberar_double(&valores);
                return false;
            }

            push_double(&valores, parcial);
        } else {
            stringstream convertir(token);
            double numero;

            if (!(convertir >> numero)) {
                liberar_double(&valores);
                return false;
            }

            push_double(&valores, numero);
        }
    }

    if (pila_double_vacia(valores)) {
        return false;
    }

    resultado = pop_double(&valores);

    if (!pila_double_vacia(valores)) {
        liberar_double(&valores);
        return false;
    }

    return true;
}

bool aplicar_operacion(double a, double b, char op, double &resultado) {
    switch (op) {
        case '+':
            resultado = a + b;
            return true;
        case '-':
            resultado = a - b;
            return true;
        case '*':
            resultado = a * b;
            return true;
        case '/':
            if (b == 0) {
                return false;
            }
            resultado = a / b;
            return true;
        case '^':
            resultado = pow(a, b);
            return true;
        default:
            return false;
    }
}
