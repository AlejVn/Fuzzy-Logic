#ifndef CONJUNTODIFUSO_H   // Guarda de inclusion para evitar doble inclusion del header
#define CONJUNTODIFUSO_H   // Define el simbolo de guarda

#include <string>           // Para usar std::string
#include <iostream>         // Para usar std::cout en metodos de visualizacion

// ============================================================
// Clase: ConjuntoDifuso
// Representa un conjunto difuso con funcion de pertenencia
// triangular o trapezoidal. Es la unidad basica del sistema.
// ============================================================
class ConjuntoDifuso {
private:
    std::string nombre;   // Nombre lingüístico del conjunto (ej: "bajo", "medio", "alto")
    double a;             // Punto izquierdo de la base (inicio del trapecio/triangulo)
    double b;             // Primer punto del tope (inicio del plateau o pico del triangulo)
    double c;             // Segundo punto del tope (fin del plateau o pico del triangulo)
    double d;             // Punto derecho de la base (fin del trapecio/triangulo)
    // Nota: Si b == c, la funcion es triangular; si b != c, es trapezoidal
    double gradoPertenencia; // Grado de pertenencia calculado durante la fuzzificacion [0,1]

public:
    // Constructor principal: inicializa todos los parametros del conjunto
    // nombre: etiqueta linguistica
    // a, b, c, d: puntos de la funcion de pertenencia trapecio/triangulo
    ConjuntoDifuso(std::string nombre, double a, double b, double c, double d);

    // Calcula el grado de pertenencia de un valor x en este conjunto
    // Retorna un valor entre 0.0 y 1.0
    double calcularPertenencia(double x) const;   // const: no modifica el objeto

    // Establece manualmente el grado de pertenencia (usado en inferencia)
    void setGradoPertenencia(double grado);

    // Retorna el grado de pertenencia almacenado actualmente
    double getGradoPertenencia() const;

    // Retorna el nombre del conjunto difuso
    std::string getNombre() const;

    // Retorna los parametros de la funcion de pertenencia
    double getA() const; // Extremo izquierdo
    double getB() const; // Inicio del nucleo
    double getC() const; // Fin del nucleo
    double getD() const; // Extremo derecho

    // Imprime en pantalla la informacion del conjunto difuso
    void mostrar() const;
};

#endif // CONJUNTODIFUSO_H
