#ifndef MOTORINFERENCIA_H   // Guarda de inclusion
#define MOTORINFERENCIA_H

#include "VariableLinguistica.h"   // Necesita las variables linguisticas
#include "BaseConocimiento.h"      // Necesita la base de conocimiento con reglas
#include <map>                     // Para mapear nombres de variables a objetos
#include <string>                  // Para std::string

// ============================================================
// Clase: MotorInferencia
// Implementa el proceso de inferencia difusa tipo Mamdani:
//   1. Fuzzificacion de entradas
//   2. Evaluacion de reglas (AND = minimo)
//   3. Agregacion de consecuentes (maximo)
//   4. Defuzzificacion (centroide)
//
// Admite dos variables de entrada y una de salida.
// ============================================================
class MotorInferencia {
private:
    // Mapa de nombre -> puntero a variable linguistica (entradas y salida)
    std::map<std::string, VariableLinguistica*> variables;

    BaseConocimiento* baseConocimiento;   // Puntero a la base de conocimiento

    // Nombre de las variables de entrada y salida registradas
    std::string nombreEntrada1;   // Nombre de la primera variable de entrada
    std::string nombreEntrada2;   // Nombre de la segunda variable de entrada
    std::string nombreSalida;     // Nombre de la variable de salida

    // Numero de puntos para la discretizacion en la defuzzificacion
    int numPuntos;

public:
    // Constructor: inicializa el motor con la base de conocimiento
    MotorInferencia(BaseConocimiento* base, int numPuntos = 1000);

    // Registra una variable linguistica en el motor (entrada o salida)
    void registrarVariable(VariableLinguistica* variable);

    // Define cuales variables son las entradas y la salida
    void setEntradas(const std::string& nombreEnt1, const std::string& nombreEnt2);
    void setSalida(const std::string& nombreSal);

    // Ejecuta el proceso completo de inferencia Mamdani
    // Retorna el valor defuzzificado (crisp output)
    double inferir(double valorEntrada1, double valorEntrada2);

private:
    // Metodo auxiliar: devuelve el minimo entre dos valores
    double minimo(double a, double b);

    // Metodo auxiliar: devuelve el maximo entre dos valores
    double maximo(double a, double b);
};

#endif // MOTORINFERENCIA_H
