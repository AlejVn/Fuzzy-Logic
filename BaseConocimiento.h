#ifndef BASECONOCIMIENTO_H   // Guarda de inclusion
#define BASECONOCIMIENTO_H

#include "ReglaDifusa.h"          // Incluye la clase de reglas difusas
#include <vector>                  // Para almacenar multiples reglas
#include <string>                  // Para el nombre del archivo

// ============================================================
// Clase: BaseConocimiento
// Almacena y gestiona el conjunto de reglas difusas del sistema.
// Permite cargar las reglas desde un archivo de texto y
// visualizarlas en pantalla.
//
// Formato del archivo de reglas:
//   IF <var1> IS <conj1> AND <var2> IS <conj2> THEN <varSal> IS <conjSal>
// ============================================================
class BaseConocimiento {
private:
    std::vector<ReglaDifusa*> reglas;   // Vector de punteros a las reglas cargadas

public:
    // Destructor: libera la memoria de todas las reglas creadas
    ~BaseConocimiento();

    // Carga las reglas desde un archivo de texto
    // Cada linea del archivo representa una regla difusa
    void cargarDesdeArchivo(const std::string& rutaArchivo);

    // Retorna el vector de punteros a las reglas
    const std::vector<ReglaDifusa*>& getReglas() const;

    // Imprime en pantalla todas las reglas cargadas en el sistema
    void mostrar() const;
};

#endif // BASECONOCIMIENTO_H
