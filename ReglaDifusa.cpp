#include "ReglaDifusa.h"   // Incluye la declaracion de la clase
#include <iostream>         // Para std::cout en mostrar()

// -------------------------------------------------------
// Constructor: almacena todos los componentes de la regla
// -------------------------------------------------------
ReglaDifusa::ReglaDifusa(
    std::string varEnt1, std::string conjEnt1,
    std::string varEnt2, std::string conjEnt2,
    std::string varSal,  std::string conjSal)
{
    this->nombreVarEntrada1  = varEnt1;    // Nombre de la primera variable de entrada
    this->nombreConjEntrada1 = conjEnt1;   // Nombre del conjunto de la primera entrada
    this->nombreVarEntrada2  = varEnt2;    // Nombre de la segunda variable de entrada
    this->nombreConjEntrada2 = conjEnt2;   // Nombre del conjunto de la segunda entrada
    this->nombreVarSalida    = varSal;     // Nombre de la variable de salida
    this->nombreConjSalida   = conjSal;    // Nombre del conjunto de salida
}

// Getters de los componentes de la regla
std::string ReglaDifusa::getNombreVarEntrada1()  const { return nombreVarEntrada1; }
std::string ReglaDifusa::getNombreConjEntrada1() const { return nombreConjEntrada1; }
std::string ReglaDifusa::getNombreVarEntrada2()  const { return nombreVarEntrada2; }
std::string ReglaDifusa::getNombreConjEntrada2() const { return nombreConjEntrada2; }
std::string ReglaDifusa::getNombreVarSalida()    const { return nombreVarSalida; }
std::string ReglaDifusa::getNombreConjSalida()   const { return nombreConjSalida; }

// -------------------------------------------------------
// mostrar: imprime la regla en formato IF-AND-THEN legible
// -------------------------------------------------------
void ReglaDifusa::mostrar() const {
    std::cout << "  IF "    << nombreVarEntrada1  // Antecedente 1: nombre de la variable
              << " IS "     << nombreConjEntrada1  // Conjunto difuso del antecedente 1
              << " AND "    << nombreVarEntrada2   // Antecedente 2: nombre de la variable
              << " IS "     << nombreConjEntrada2  // Conjunto difuso del antecedente 2
              << " THEN "   << nombreVarSalida     // Consecuente: nombre de la variable de salida
              << " IS "     << nombreConjSalida    // Conjunto difuso del consecuente
              << std::endl;                        // Salto de linea al final
}
