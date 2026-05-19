#include "ConjuntoDifuso.h"   // Incluye la declaracion de la clase
#include <iostream>            // Para std::cout
#include <iomanip>             // Para std::setprecision y std::fixed en la salida

// -------------------------------------------------------
// Constructor: inicializa el conjunto difuso con sus parametros
// -------------------------------------------------------
ConjuntoDifuso::ConjuntoDifuso(std::string nombre, double a, double b, double c, double d) {
    this->nombre = nombre;         // Asigna el nombre lingüístico del conjunto
    this->a = a;                   // Extremo izquierdo de la base
    this->b = b;                   // Inicio del nucleo (plateau o pico)
    this->c = c;                   // Fin del nucleo
    this->d = d;                   // Extremo derecho de la base
    this->gradoPertenencia = 0.0;  // Inicializa el grado de pertenencia en 0
}

// -------------------------------------------------------
// calcularPertenencia: evalua la funcion de pertenencia
// trapezoidal/triangular para el valor x dado.
// Retorna un double entre 0.0 y 1.0
// -------------------------------------------------------
double ConjuntoDifuso::calcularPertenencia(double x) const {
    // Si x esta fuera del soporte [a, d], la pertenencia es 0
    if (x <= a || x >= d) return 0.0;

    // Si x esta en el nucleo [b, c], la pertenencia es 1
    if (x >= b && x <= c) return 1.0;

    // Si x esta en la rampa izquierda (entre a y b), calcula proporcionalmente
    if (x > a && x < b) {
        return (x - a) / (b - a);   // Interpolacion lineal ascendente
    }

    // Si x esta en la rampa derecha (entre c y d), calcula proporcionalmente
    if (x > c && x < d) {
        return (d - x) / (d - c);   // Interpolacion lineal descendente
    }

    return 0.0;   // Caso por defecto (no deberia llegar aqui)
}

// -------------------------------------------------------
// setGradoPertenencia: asigna un grado de pertenencia
// Usado externamente durante fuzzificacion e inferencia
// -------------------------------------------------------
void ConjuntoDifuso::setGradoPertenencia(double grado) {
    this->gradoPertenencia = grado;   // Almacena el grado recibido
}

// -------------------------------------------------------
// getGradoPertenencia: retorna el grado de pertenencia
// almacenado actualmente en el conjunto
// -------------------------------------------------------
double ConjuntoDifuso::getGradoPertenencia() const {
    return gradoPertenencia;   // Devuelve el valor almacenado
}

// -------------------------------------------------------
// getNombre: retorna el nombre lingüístico del conjunto
// -------------------------------------------------------
std::string ConjuntoDifuso::getNombre() const {
    return nombre;   // Devuelve el string con el nombre
}

// Getters de los parametros de la funcion de pertenencia
double ConjuntoDifuso::getA() const { return a; }   // Extremo izquierdo
double ConjuntoDifuso::getB() const { return b; }   // Inicio del nucleo
double ConjuntoDifuso::getC() const { return c; }   // Fin del nucleo
double ConjuntoDifuso::getD() const { return d; }   // Extremo derecho

// -------------------------------------------------------
// mostrar: imprime en pantalla la informacion del conjunto
// -------------------------------------------------------
void ConjuntoDifuso::mostrar() const {
    std::cout << "    Conjunto: " << nombre;                          // Muestra el nombre
    std::cout << "  [a=" << a << ", b=" << b;                        // Muestra parametros a y b
    std::cout << ", c=" << c << ", d=" << d << "]";                   // Muestra parametros c y d
    std::cout << "  Pertenencia actual: "
              << std::fixed << std::setprecision(4)                   // Formato con 4 decimales
              << gradoPertenencia << std::endl;                       // Muestra grado de pertenencia
}
