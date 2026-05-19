#include "BaseConocimiento.h"   // Incluye la declaracion de la clase
#include <fstream>               // Para leer archivos (ifstream)
#include <sstream>               // Para parsear lineas (istringstream)
#include <iostream>              // Para mensajes de error e impresion

// -------------------------------------------------------
// Destructor: libera la memoria de cada regla creada
// -------------------------------------------------------
BaseConocimiento::~BaseConocimiento() {
    for (auto* r : reglas) {   // Recorre cada puntero de regla en el vector
        delete r;               // Libera la memoria del objeto ReglaDifusa
    }
    reglas.clear();             // Vacia el vector de punteros
}

// -------------------------------------------------------
// cargarDesdeArchivo: lee reglas desde un archivo de texto.
// Formato esperado de cada linea:
//   IF <var1> IS <conj1> AND <var2> IS <conj2> THEN <varSal> IS <conjSal>
// -------------------------------------------------------
void BaseConocimiento::cargarDesdeArchivo(const std::string& rutaArchivo) {
    std::ifstream archivo(rutaArchivo);         // Abre el archivo en modo lectura
    if (!archivo.is_open()) {                   // Verifica si el archivo se abrio bien
        std::cerr << "ERROR: No se pudo abrir el archivo de reglas: "
                  << rutaArchivo << std::endl;
        return;                                 // Sale si no pudo abrir el archivo
    }

    std::string linea;                          // Variable para leer cada linea
    while (std::getline(archivo, linea)) {      // Lee el archivo linea por linea
        if (linea.empty()) continue;            // Ignora lineas en blanco
        if (linea[0] == '#') continue;          // Ignora comentarios con '#'

        // Parseo de la linea con el formato:
        // IF var1 IS conj1 AND var2 IS conj2 THEN varSal IS conjSal
        std::istringstream ss(linea);          // Crea stream de la linea actual
        std::string tok;                        // Token temporal para leer palabras clave

        std::string varEnt1, conjEnt1;         // Componentes del primer antecedente
        std::string varEnt2, conjEnt2;         // Componentes del segundo antecedente
        std::string varSal,  conjSal;          // Componentes del consecuente

        ss >> tok;                              // Lee "IF" (palabra clave, se descarta)
        ss >> varEnt1;                          // Lee el nombre de la primera variable
        ss >> tok;                              // Lee "IS" (se descarta)
        ss >> conjEnt1;                         // Lee el nombre del primer conjunto
        ss >> tok;                              // Lee "AND" (se descarta)
        ss >> varEnt2;                          // Lee el nombre de la segunda variable
        ss >> tok;                              // Lee "IS" (se descarta)
        ss >> conjEnt2;                         // Lee el nombre del segundo conjunto
        ss >> tok;                              // Lee "THEN" (se descarta)
        ss >> varSal;                           // Lee el nombre de la variable de salida
        ss >> tok;                              // Lee "IS" (se descarta)
        ss >> conjSal;                          // Lee el nombre del conjunto de salida

        // Verifica que se hayan leido todos los componentes correctamente
        if (varEnt1.empty() || conjEnt1.empty() ||
            varEnt2.empty() || conjEnt2.empty() ||
            varSal.empty()  || conjSal.empty()) {
            std::cerr << "ADVERTENCIA: Regla malformada ignorada: " << linea << std::endl;
            continue;                           // Salta reglas mal formadas
        }

        // Crea el objeto ReglaDifusa con los datos leidos y lo agrega al vector
        ReglaDifusa* regla = new ReglaDifusa(
            varEnt1, conjEnt1,   // Primer antecedente
            varEnt2, conjEnt2,   // Segundo antecedente
            varSal,  conjSal     // Consecuente
        );
        reglas.push_back(regla);   // Agrega la nueva regla al vector
    }

    archivo.close();   // Cierra el archivo al terminar
}

// -------------------------------------------------------
// getReglas: retorna el vector con todas las reglas cargadas
// -------------------------------------------------------
const std::vector<ReglaDifusa*>& BaseConocimiento::getReglas() const {
    return reglas;   // Devuelve referencia constante al vector
}

// -------------------------------------------------------
// mostrar: imprime en pantalla todas las reglas de la base
// -------------------------------------------------------
void BaseConocimiento::mostrar() const {
    std::cout << "=== BASE DE CONOCIMIENTO (" << reglas.size() << " reglas) ===" << std::endl;
    for (const auto* r : reglas) {   // Recorre cada regla
        r->mostrar();                 // Delega la impresion a la propia regla
    }
}
