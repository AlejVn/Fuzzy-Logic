#include "CargadorVariables.h"   // Incluye la declaracion de la clase
#include <fstream>                // Para leer archivos (ifstream)
#include <sstream>                // Para parsear lineas (istringstream)
#include <iostream>               // Para mensajes de error/info

// -------------------------------------------------------
// cargarDesdeArchivo: lee el archivo y construye objetos
// VariableLinguistica y ConjuntoDifuso segun el formato:
//   VARIABLE <nombre> <rangoMin> <rangoMax>
//   CONJUNTO <nombre> <a> <b> <c> <d>
// -------------------------------------------------------
std::vector<VariableLinguistica*> CargadorVariables::cargarDesdeArchivo(const std::string& rutaArchivo) {
    std::vector<VariableLinguistica*> variables;   // Vector resultado que se llenara

    std::ifstream archivo(rutaArchivo);            // Abre el archivo en modo lectura
    if (!archivo.is_open()) {                      // Verifica si el archivo se abrio correctamente
        std::cerr << "ERROR: No se pudo abrir el archivo: " << rutaArchivo << std::endl;
        return variables;                          // Retorna el vector vacio si fallo la apertura
    }

    std::string linea;                            // Variable para leer cada linea del archivo
    VariableLinguistica* varActual = nullptr;     // Puntero a la variable que se esta construyendo

    while (std::getline(archivo, linea)) {        // Lee el archivo linea por linea
        if (linea.empty()) continue;              // Ignora lineas en blanco
        if (linea[0] == '#') continue;            // Ignora comentarios que empiezan con '#'

        std::istringstream ss(linea);             // Crea un stream a partir de la linea
        std::string tipo;                         // Primera palabra: "VARIABLE" o "CONJUNTO"
        ss >> tipo;                               // Lee el tipo de entrada

        if (tipo == "VARIABLE") {                 // Si la linea define una variable linguistica
            std::string nombreVar;                // Nombre de la variable
            double rMin, rMax;                    // Rango minimo y maximo
            ss >> nombreVar >> rMin >> rMax;      // Lee los tres campos de la linea
            varActual = new VariableLinguistica(nombreVar, rMin, rMax);   // Crea la variable
            variables.push_back(varActual);       // La agrega al vector de resultado
        }
        else if (tipo == "CONJUNTO") {            // Si la linea define un conjunto difuso
            if (varActual == nullptr) {           // Verifica que ya haya una variable activa
                std::cerr << "ERROR: CONJUNTO definido sin VARIABLE previa." << std::endl;
                continue;                         // Salta esta linea si no hay variable activa
            }
            std::string nombreConj;              // Nombre del conjunto
            double a, b, c, d;                  // Parametros de la funcion de pertenencia
            ss >> nombreConj >> a >> b >> c >> d;   // Lee los cinco campos de la linea
            ConjuntoDifuso* conj = new ConjuntoDifuso(nombreConj, a, b, c, d);   // Crea el conjunto
            varActual->agregarConjunto(conj);    // Agrega el conjunto a la variable actual
        }
        // Si la palabra clave no es reconocida, simplemente se ignora la linea
    }

    archivo.close();      // Cierra el archivo al terminar la lectura
    return variables;     // Retorna el vector con todas las variables construidas
}
