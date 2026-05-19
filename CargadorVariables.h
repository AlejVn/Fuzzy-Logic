#ifndef CARGADORVARIABLES_H   // Guarda de inclusion
#define CARGADORVARIABLES_H

#include "VariableLinguistica.h"   // Necesita la clase de variables linguisticas
#include <vector>                   // Para el vector de variables cargadas
#include <string>                   // Para nombres de archivo

// ============================================================
// Clase: CargadorVariables
// Responsable de leer un archivo de texto con la descripcion
// de las variables linguisticas y construir los objetos
// correspondientes en memoria.
//
// Formato del archivo:
//   VARIABLE <nombre> <rangoMin> <rangoMax>
//   CONJUNTO <nombre> <a> <b> <c> <d>
//   CONJUNTO ...
//   VARIABLE ...
//   ...
// ============================================================
class CargadorVariables {
public:
    // Lee el archivo indicado y construye las variables linguisticas
    // Retorna un vector con punteros a las variables creadas
    // El llamador es responsable de liberar la memoria
    static std::vector<VariableLinguistica*> cargarDesdeArchivo(const std::string& rutaArchivo);
};

#endif // CARGADORVARIABLES_H
