#include "VariableLinguistica.h"   // Incluye la declaracion de la clase
#include <iostream>                 // Para std::cout
#include <iomanip>                  // Para formato de numeros

// -------------------------------------------------------
// Constructor: inicializa la variable con nombre y rango
// -------------------------------------------------------
VariableLinguistica::VariableLinguistica(std::string nombre, double rangoMin, double rangoMax) {
    this->nombre = nombre;       // Almacena el nombre de la variable
    this->rangoMin = rangoMin;   // Establece el limite inferior del universo
    this->rangoMax = rangoMax;   // Establece el limite superior del universo
    this->valorActual = 0.0;     // Inicializa el valor actual en 0
}

// -------------------------------------------------------
// Destructor: libera la memoria dinamica de los conjuntos
// -------------------------------------------------------
VariableLinguistica::~VariableLinguistica() {
    for (auto* c : conjuntos) {   // Recorre cada puntero en el vector de conjuntos
        delete c;                  // Libera la memoria del conjunto difuso
    }
    conjuntos.clear();             // Vacia el vector de punteros
}

// -------------------------------------------------------
// agregarConjunto: incorpora un conjunto difuso a la variable
// El puntero pasa a ser responsabilidad de esta clase
// -------------------------------------------------------
void VariableLinguistica::agregarConjunto(ConjuntoDifuso* conjunto) {
    conjuntos.push_back(conjunto);   // Agrega el puntero al vector de conjuntos
}

// -------------------------------------------------------
// fuzzificar: recibe un valor real y calcula el grado de
// pertenencia de ese valor en CADA conjunto de la variable
// -------------------------------------------------------
void VariableLinguistica::fuzzificar(double valor) {
    this->valorActual = valor;          // Almacena el valor que se esta fuzzificando
    for (auto* c : conjuntos) {         // Recorre cada conjunto difuso de la variable
        double mu = c->calcularPertenencia(valor);   // Calcula el grado de pertenencia
        c->setGradoPertenencia(mu);                  // Guarda el grado en el conjunto
    }
}

// -------------------------------------------------------
// getConjunto: busca y retorna un conjunto por su nombre
// Retorna nullptr si no se encuentra
// -------------------------------------------------------
ConjuntoDifuso* VariableLinguistica::getConjunto(const std::string& nombreConjunto) {
    for (auto* c : conjuntos) {                    // Recorre todos los conjuntos
        if (c->getNombre() == nombreConjunto) {    // Compara el nombre
            return c;                              // Retorna el puntero si coincide
        }
    }
    return nullptr;   // No encontrado: retorna puntero nulo
}

// -------------------------------------------------------
// getConjuntos: retorna referencia constante al vector
// de punteros de todos los conjuntos de la variable
// -------------------------------------------------------
const std::vector<ConjuntoDifuso*>& VariableLinguistica::getConjuntos() const {
    return conjuntos;   // Devuelve el vector completo
}

// Getters simples de los atributos privados
std::string VariableLinguistica::getNombre() const { return nombre; }
double VariableLinguistica::getRangoMin() const { return rangoMin; }
double VariableLinguistica::getRangoMax() const { return rangoMax; }

// -------------------------------------------------------
// mostrar: imprime en pantalla la variable y sus conjuntos
// con sus grados de pertenencia actuales
// -------------------------------------------------------
void VariableLinguistica::mostrar() const {
    // Encabezado de la variable con su nombre y rango
    std::cout << "Variable: " << nombre
              << "  Rango: [" << rangoMin << ", " << rangoMax << "]" << std::endl;

    // Muestra cada conjunto difuso usando su propio metodo mostrar()
    for (const auto* c : conjuntos) {
        c->mostrar();   // Delega la impresion a cada conjunto
    }
}
