#ifndef REGLADIFUSA_H   // Guarda de inclusion
#define REGLADIFUSA_H

#include <string>    // Para std::string

// ============================================================
// Clase: ReglaDifusa
// Representa una regla de inferencia difusa tipo Mamdani:
//   IF <var1> IS <conj1> AND <var2> IS <conj2> THEN <varSalida> IS <conjSalida>
//
// La regla almacena los nombres de las variables y conjuntos
// involucrados, no los punteros directos, para mantener
// independencia entre la base de conocimiento y las variables.
// ============================================================
class ReglaDifusa {
private:
    std::string nombreVarEntrada1;    // Nombre de la primera variable de entrada
    std::string nombreConjEntrada1;   // Nombre del conjunto difuso de la primera entrada
    std::string nombreVarEntrada2;    // Nombre de la segunda variable de entrada
    std::string nombreConjEntrada2;   // Nombre del conjunto difuso de la segunda entrada
    std::string nombreVarSalida;      // Nombre de la variable de salida
    std::string nombreConjSalida;     // Nombre del conjunto difuso de la salida

public:
    // Constructor: inicializa todos los componentes de la regla
    ReglaDifusa(
        std::string varEnt1, std::string conjEnt1,
        std::string varEnt2, std::string conjEnt2,
        std::string varSal,  std::string conjSal
    );

    // Getters para acceder a los componentes de la regla
    std::string getNombreVarEntrada1() const;
    std::string getNombreConjEntrada1() const;
    std::string getNombreVarEntrada2() const;
    std::string getNombreConjEntrada2() const;
    std::string getNombreVarSalida() const;
    std::string getNombreConjSalida() const;

    // Imprime la regla en formato legible "IF ... AND ... THEN ..."
    void mostrar() const;
};

#endif // REGLADIFUSA_H
