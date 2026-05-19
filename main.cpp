// ============================================================
// main.cpp
// Programa principal del Sistema de Inferencia Difusa Mamdani
// Caso de estudio: Propina en un restaurante
//   Entradas: Calidad del servicio [0,10], Calidad de la comida [0,10]
//   Salida:   Porcentaje de propina [0,30]
//
// Estructura del proyecto:
//   Fase 1: Variables linguisticas y fuzzificacion
//   Fase 2: Base de conocimiento con reglas
//   Fase 3: Motor de inferencia Mamdani
//   Fase 4: Validacion con multiples casos de prueba
// ============================================================

#include <iostream>                  // Para std::cout, std::endl
#include <iomanip>                   // Para std::setprecision, std::fixed
#include "ConjuntoDifuso.h"          // Clase ConjuntoDifuso
#include "VariableLinguistica.h"     // Clase VariableLinguistica
#include "CargadorVariables.h"       // Clase para cargar variables desde archivo
#include "BaseConocimiento.h"        // Clase BaseConocimiento
#include "MotorInferencia.h"         // Clase MotorInferencia

// -------------------------------------------------------
// Funcion auxiliar: imprime una linea divisoria decorativa
// -------------------------------------------------------
void separador(const std::string& titulo) {
    std::cout << "\n============================================================" << std::endl;
    std::cout << "  " << titulo << std::endl;              // Muestra el titulo de la seccion
    std::cout << "============================================================" << std::endl;
}

// -------------------------------------------------------
// main: punto de entrada del programa
// -------------------------------------------------------
int main() {

    // ====================================================
    // FASE 1: Variables Linguisticas y Fuzzificacion
    // ====================================================
    separador("FASE 1 - VARIABLES LINGUISTICAS Y FUZZIFICACION");

    // Carga las variables linguisticas desde el archivo de configuracion
    std::cout << "\nCargando variables desde 'variables.txt'..." << std::endl;
    std::vector<VariableLinguistica*> variables =
        CargadorVariables::cargarDesdeArchivo("variables.txt");   // Lee y construye los objetos

    // Verifica que se hayan cargado variables correctamente
    if (variables.empty()) {
        std::cerr << "ERROR: No se cargaron variables. Verifica el archivo 'variables.txt'." << std::endl;
        return 1;   // Termina el programa con codigo de error
    }

    // Muestra en pantalla todas las variables cargadas (sin fuzzificar aun)
    std::cout << "\n--- Variables cargadas ---" << std::endl;
    for (auto* v : variables) {
        v->mostrar();           // Imprime la variable y sus conjuntos difusos
        std::cout << std::endl; // Espacio entre variables
    }

    // Demuestra la fuzzificacion con valores de prueba para cada variable
    std::cout << "\n--- Prueba de fuzzificacion ---" << std::endl;
    double prueba1 = 6.5;   // Valor de prueba para la primera variable
    double prueba2 = 7.0;   // Valor de prueba para la segunda variable
    double prueba3 = 15.0;  // Valor de prueba para la variable de salida

    if (variables.size() >= 1) {
        std::cout << "Fuzzificando " << variables[0]->getNombre()
                  << " con valor = " << prueba1 << std::endl;
        variables[0]->fuzzificar(prueba1);   // Calcula grados de pertenencia en todos los conjuntos
        variables[0]->mostrar();             // Muestra los resultados de la fuzzificacion
        std::cout << std::endl;
    }
    if (variables.size() >= 2) {
        std::cout << "Fuzzificando " << variables[1]->getNombre()
                  << " con valor = " << prueba2 << std::endl;
        variables[1]->fuzzificar(prueba2);   // Fuzzifica la segunda variable
        variables[1]->mostrar();
        std::cout << std::endl;
    }
    if (variables.size() >= 3) {
        std::cout << "Fuzzificando " << variables[2]->getNombre()
                  << " con valor = " << prueba3 << std::endl;
        variables[2]->fuzzificar(prueba3);   // Fuzzifica la variable de salida (solo demo)
        variables[2]->mostrar();
        std::cout << std::endl;
    }

    // ====================================================
    // FASE 2: Base de Conocimiento de Reglas Difusas
    // ====================================================
    separador("FASE 2 - BASE DE CONOCIMIENTO DE REGLAS DIFUSAS");

    BaseConocimiento base;   // Crea el objeto que gestiona las reglas
    base.cargarDesdeArchivo("reglas.txt");   // Carga las reglas del archivo de texto
    base.mostrar();                          // Imprime todas las reglas cargadas en pantalla

    // ====================================================
    // FASE 3: Motor de Inferencia Mamdani
    // ====================================================
    separador("FASE 3 - MOTOR DE INFERENCIA FUZZY MAMDANI");

    // Crea el motor de inferencia apuntando a la base de conocimiento
    MotorInferencia motor(&base, 100);   // 1000 puntos para la discretizacion del centroide

    // Registra cada variable cargada en el motor de inferencia
    for (auto* v : variables) {
        motor.registrarVariable(v);   // El motor mapea el nombre de la variable al objeto
    }

    // Indica al motor cuales son las variables de entrada y de salida
    // Deben coincidir exactamente con los nombres en el archivo de variables
    motor.setEntradas("servicio", "comida");   // Primera y segunda variable de entrada
    motor.setSalida("propina");                 // Variable de salida

    // Realiza una inferencia de prueba con valores especificos
    double valServicio = 6.5;    // Valor crisp de la calidad del servicio
    double valComida   = 7.0;    // Valor crisp de la calidad de la comida
    std::cout << "\nInferencia con servicio=" << valServicio
              << " y comida=" << valComida << std::endl;
    double resultado = motor.inferir(valServicio, valComida);   // Ejecuta el proceso completo

    // Muestra el resultado final de la inferencia
    std::cout << "\n>>> PROPINA SUGERIDA: " << std::fixed
              << std::setprecision(2) << resultado << "%" << std::endl;

    // ====================================================
    // FASE 4: Validacion con multiples casos de prueba
    // ====================================================
    separador("FASE 4 - VALIDACION CON MULTIPLES CASOS");

    // Define los casos de prueba como pares {servicio, comida}
    double casosServicio[] = {3.5, 3.0, 5.0, 7.0, 9.0};   // Valores de servicio para probar
    double casosComida[]   = {6.6, 4.0, 5.0, 6.0, 9.0};   // Valores de comida para probar
    int numCasos = 5;   // Cantidad de casos de prueba

    std::cout << "\n" << std::left
              << std::setw(12) << "Servicio"    // Encabezado columna servicio
              << std::setw(12) << "Comida"      // Encabezado columna comida
              << std::setw(12) << "Propina(%)"  // Encabezado columna resultado
              << std::endl;
    std::cout << std::string(36, '-') << std::endl;   // Linea separadora

    // Itera sobre cada caso de prueba y muestra los resultados
    for (int i = 0; i < numCasos; i++) {
        double s = casosServicio[i];   // Valor de servicio del caso i
        double c = casosComida[i];     // Valor de comida del caso i

        // Ejecuta la inferencia para este caso (la traza detallada se omite aqui
        // para no saturar la pantalla; se puede activar quitando la redireccion)
        std::cout << "\n--- Caso " << (i+1) << ": servicio=" << s
                  << ", comida=" << c << " ---" << std::endl;
        double res = motor.inferir(s, c);   // Ejecuta la inferencia completa

        // Tabla de resultados
        std::cout << std::left
                  << std::setw(12) << s          // Muestra el valor de servicio
                  << std::setw(12) << c          // Muestra el valor de comida
                  << std::setw(12) << std::fixed << std::setprecision(2) << res  // Resultado
                  << std::endl;
    }

    // ====================================================
    // Liberacion de memoria dinamica
    // ====================================================
    for (auto* v : variables) {
        delete v;   // Libera cada variable linguistica creada por el cargador
    }
    variables.clear();   // Vacia el vector de punteros

    std::cout << "\nPrograma terminado correctamente." << std::endl;
    return 0;   // Retorna 0 indicando ejecucion exitosa
}
