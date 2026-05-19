#include "MotorInferencia.h"   // Incluye la declaracion de la clase
#include <iostream>             // Para std::cout en la traza
#include <iomanip>              // Para formato de numeros en la salida
#include <vector>               // Para los vectores de discretizacion
#include <algorithm>            // Para std::max_element

// -------------------------------------------------------
// Constructor: guarda la referencia a la base de conocimiento
// y establece el numero de puntos para la defuzzificacion
// -------------------------------------------------------
MotorInferencia::MotorInferencia(BaseConocimiento* base, int numPuntos) {
    this->baseConocimiento = base;     // Almacena el puntero a la base de conocimiento
    this->numPuntos = numPuntos;       // Numero de puntos para la discretizacion del centroide
}

// -------------------------------------------------------
// registrarVariable: agrega una variable linguistica al mapa
// del motor usando su nombre como clave de busqueda
// -------------------------------------------------------
void MotorInferencia::registrarVariable(VariableLinguistica* variable) {
    variables[variable->getNombre()] = variable;   // Inserta en el mapa con el nombre como clave
}

// -------------------------------------------------------
// setEntradas: define los nombres de las dos variables de entrada
// -------------------------------------------------------
void MotorInferencia::setEntradas(const std::string& nombreEnt1, const std::string& nombreEnt2) {
    this->nombreEntrada1 = nombreEnt1;   // Almacena el nombre de la primera entrada
    this->nombreEntrada2 = nombreEnt2;   // Almacena el nombre de la segunda entrada
}

// -------------------------------------------------------
// setSalida: define el nombre de la variable de salida
// -------------------------------------------------------
void MotorInferencia::setSalida(const std::string& nombreSal) {
    this->nombreSalida = nombreSal;   // Almacena el nombre de la variable de salida
}

// -------------------------------------------------------
// minimo: retorna el menor de dos valores double
// Implementa el operador AND difuso (t-norma minimo)
// -------------------------------------------------------
double MotorInferencia::minimo(double a, double b) {
    return (a < b) ? a : b;   // Operador ternario para retornar el minimo
}

// -------------------------------------------------------
// maximo: retorna el mayor de dos valores double
// Implementa el operador de agregacion (s-norma maximo)
// -------------------------------------------------------
double MotorInferencia::maximo(double a, double b) {
    return (a > b) ? a : b;   // Operador ternario para retornar el maximo
}

// -------------------------------------------------------
// inferir: proceso completo de inferencia Mamdani
// Recibe dos valores crisp de entrada y retorna uno de salida
// -------------------------------------------------------
double MotorInferencia::inferir(double valorEntrada1, double valorEntrada2) {

    // ====================================================
    // PASO 1: FUZZIFICACION
    // Calcula los grados de pertenencia de cada entrada
    // en sus respectivos conjuntos difusos
    // ====================================================
    std::cout << "\n========================================" << std::endl;
    std::cout << "PASO 1: FUZZIFICACION" << std::endl;
    std::cout << "========================================" << std::endl;

    VariableLinguistica* varEnt1 = variables[nombreEntrada1];   // Obtiene la primera variable de entrada
    VariableLinguistica* varEnt2 = variables[nombreEntrada2];   // Obtiene la segunda variable de entrada
    VariableLinguistica* varSal  = variables[nombreSalida];     // Obtiene la variable de salida

    varEnt1->fuzzificar(valorEntrada1);   // Fuzzifica la primera entrada con su valor real
    varEnt2->fuzzificar(valorEntrada2);   // Fuzzifica la segunda entrada con su valor real

    // Muestra los resultados de la fuzzificacion
    std::cout << nombreEntrada1 << " = " << valorEntrada1 << std::endl;
    varEnt1->mostrar();   // Muestra los grados de pertenencia de la primera entrada
    std::cout << nombreEntrada2 << " = " << valorEntrada2 << std::endl;
    varEnt2->mostrar();   // Muestra los grados de pertenencia de la segunda entrada

    // ====================================================
    // PASO 2: EVALUACION DE REGLAS Y AGREGACION
    // Para cada regla: AND = minimo de los antecedentes
    // Agrega consecuentes: maximo de activaciones por conjunto
    // ====================================================
    std::cout << "\n========================================" << std::endl;
    std::cout << "PASO 2: EVALUACION DE REGLAS" << std::endl;
    std::cout << "========================================" << std::endl;

    // Reinicia todos los grados de pertenencia de la variable de salida a 0
    for (auto* c : varSal->getConjuntos()) {
        c->setGradoPertenencia(0.0);   // Resetea cada conjunto de salida antes de agregar
    }

    // Recorre cada regla de la base de conocimiento
    for (const auto* regla : baseConocimiento->getReglas()) {
        // Obtiene el grado de pertenencia del primer antecedente
        ConjuntoDifuso* cEnt1 = varEnt1->getConjunto(regla->getNombreConjEntrada1());
        // Obtiene el grado de pertenencia del segundo antecedente
        ConjuntoDifuso* cEnt2 = varEnt2->getConjunto(regla->getNombreConjEntrada2());
        // Obtiene el conjunto de salida del consecuente
        ConjuntoDifuso* cSal  = varSal->getConjunto(regla->getNombreConjSalida());

        // Verifica que todos los conjuntos referenciados existan
        if (!cEnt1 || !cEnt2 || !cSal) {
            std::cerr << "ADVERTENCIA: Regla referencia conjunto inexistente." << std::endl;
            continue;   // Salta esta regla si alguna referencia no existe
        }

        double mu1 = cEnt1->getGradoPertenencia();   // Grado de pertenencia del antecedente 1
        double mu2 = cEnt2->getGradoPertenencia();   // Grado de pertenencia del antecedente 2

        double activacion = minimo(mu1, mu2);         // AND difuso: minimo de los dos antecedentes

        // Agrega la activacion al consecuente usando el operador maximo
        double acumulado = maximo(cSal->getGradoPertenencia(), activacion);
        cSal->setGradoPertenencia(acumulado);         // Guarda el maximo acumulado en el consecuente

        // Traza de la regla evaluada
        regla->mostrar();   // Imprime la regla en formato IF-AND-THEN
        std::cout << "    mu(" << regla->getNombreConjEntrada1() << ")=" << std::fixed
                  << std::setprecision(4) << mu1
                  << "  mu(" << regla->getNombreConjEntrada2() << ")=" << mu2
                  << "  activacion(min)=" << activacion
                  << "  acumulado en '" << regla->getNombreConjSalida() << "'=" << acumulado
                  << std::endl;
    }

    // ====================================================
    // PASO 3: DEFUZZIFICACION - Metodo del Centroide
    // Se discretiza el universo de discurso de la salida
    // y se calcula el centro de gravedad del area agregada
    // ====================================================
    std::cout << "\n========================================" << std::endl;
    std::cout << "PASO 3: DEFUZZIFICACION (Centroide)" << std::endl;
    std::cout << "========================================" << std::endl;

    double rMin = varSal->getRangoMin();   // Limite inferior del universo de la salida
    double rMax = varSal->getRangoMax();   // Limite superior del universo de la salida
    double paso = (rMax - rMin) / numPuntos;   // Ancho de cada intervalo discreto

    double sumaNumerador   = 0.0;   // Acumulador del numerador del centroide: sum(x * mu(x))
    double sumaDenominador = 0.0;   // Acumulador del denominador: sum(mu(x))

    // Recorre cada punto del universo de discurso discretizado
    for (int i = 0; i <= numPuntos; i++) {
        double x = rMin + i * paso;   // Valor del punto actual en el universo

        double muAgregado = 0.0;      // Grado de pertenencia agregado en este punto

        // Calcula el maximo de todos los consecuentes truncados en este punto x
        for (const auto* conj : varSal->getConjuntos()) {
            double muConj = conj->calcularPertenencia(x);                // mu del conjunto en x
            double nivel  = conj->getGradoPertenencia();                 // Nivel de activacion (corte)
            double muTrunc = minimo(muConj, nivel);                      // Truncamiento: min(mu, nivel)
            muAgregado = maximo(muAgregado, muTrunc);                    // Agrega con maximo
        }

        sumaNumerador   += x * muAgregado;   // Acumula x ponderado por su grado
        sumaDenominador += muAgregado;        // Acumula el grado total
    }

    // Calcula el centroide; si el denominador es 0, retorna el centro del rango
    double resultado = (sumaDenominador > 0.0)
                       ? (sumaNumerador / sumaDenominador)   // Formula del centroide
                       : ((rMin + rMax) / 2.0);             // Centro del rango como valor por defecto

    // Muestra los grados de activacion de cada conjunto de salida
    std::cout << "Conjuntos de salida activados:" << std::endl;
    varSal->mostrar();   // Imprime los grados de pertenencia de la variable de salida

    std::cout << "\nValor defuzzificado (centroide): "
              << std::fixed << std::setprecision(4) << resultado << std::endl;

    return resultado;   // Retorna el valor crisp de salida
}
