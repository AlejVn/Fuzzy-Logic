#ifndef VARIABLELINGUISTICA_H   // Guarda de inclusion
#define VARIABLELINGUISTICA_H

#include "ConjuntoDifuso.h"   // Incluye la clase de conjuntos difusos
#include <string>              // Para std::string
#include <vector>              // Para almacenar multiples conjuntos difusos

// ============================================================
// Clase: VariableLinguistica
// Representa una variable linguistica fuzzy, compuesta por
// multiples conjuntos difusos y definida en un rango [min, max].
// ============================================================
class VariableLinguistica {
private:
    std::string nombre;                       // Nombre de la variable (ej: "temperatura")
    double rangoMin;                          // Valor minimo del universo de discurso
    double rangoMax;                          // Valor maximo del universo de discurso
    std::vector<ConjuntoDifuso*> conjuntos;   // Lista de conjuntos difusos que conforman la variable
    double valorActual;                       // Ultimo valor real fuzzificado

public:
    // Constructor: inicializa la variable con su nombre y rango
    VariableLinguistica(std::string nombre, double rangoMin, double rangoMax);

    // Destructor: libera la memoria de los conjuntos difusos creados
    ~VariableLinguistica();

    // Agrega un conjunto difuso a la variable
    void agregarConjunto(ConjuntoDifuso* conjunto);

    // Fuzzificacion: dado un valor real, calcula la pertenencia en cada conjunto
    void fuzzificar(double valor);

    // Retorna el conjunto difuso con el nombre especificado (nullptr si no existe)
    ConjuntoDifuso* getConjunto(const std::string& nombreConjunto);

    // Retorna todos los conjuntos difusos de la variable
    const std::vector<ConjuntoDifuso*>& getConjuntos() const;

    // Retorna el nombre de la variable
    std::string getNombre() const;

    // Retorna el rango minimo
    double getRangoMin() const;

    // Retorna el rango maximo
    double getRangoMax() const;

    // Imprime en pantalla toda la informacion de la variable y sus conjuntos
    void mostrar() const;
};

#endif // VARIABLELINGUISTICA_H
