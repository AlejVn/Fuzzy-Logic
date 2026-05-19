# Sistema de Inferencia Difusa - Recomendador de Propinas

Sistema de inferencia difusa tipo **Mamdani** implementado en C++, que recomienda el porcentaje de propina en un restaurante a partir de la calidad del servicio y la calidad de la comida.

Proyecto desarrollado para el curso de **Introducción a la Inteligencia Artificial** — Pontificia Universidad Javeriana, Cuarto Semestre.

---

## Descripción

El sistema toma dos entradas numéricas en escala [0, 10] y produce una recomendación de propina en el rango [0, 30]% siguiendo el proceso clásico de inferencia difusa:

1. **Fuzzificación** — convierte los valores crisp de entrada en grados de pertenencia sobre conjuntos difusos.
2. **Evaluación de reglas** — aplica el operador MIN (AND) sobre los antecedentes de cada regla.
3. **Agregación** — combina las activaciones de todas las reglas con el operador MAX.
4. **Defuzzificación** — obtiene el valor crisp de salida usando el método del centroide (centro de gravedad).

---

## Variables lingüísticas

### Entradas

| Variable    | Rango  | Conjuntos difusos                       |
|-------------|--------|-----------------------------------------|
| `servicio`  | [0, 10] | `malo`, `regular`, `bueno`             |
| `comida`    | [0, 10] | `mala`, `aceptable`, `excelente`       |

### Salida

| Variable   | Rango   | Conjuntos difusos             |
|------------|---------|-------------------------------|
| `propina`  | [0, 30] | `baja`, `media`, `alta`      |

Todos los conjuntos difusos están definidos con funciones de pertenencia **trapezoidales** (incluyendo hombros izquierdo y derecho para los extremos del universo de discurso).

---

## Base de conocimiento

El sistema incluye **9 reglas** que cubren todas las combinaciones de calidad de servicio y calidad de comida:

```
IF servicio IS malo    AND comida IS mala      THEN propina IS baja
IF servicio IS malo    AND comida IS aceptable THEN propina IS baja
IF servicio IS malo    AND comida IS excelente THEN propina IS media
IF servicio IS regular AND comida IS mala      THEN propina IS baja
IF servicio IS regular AND comida IS aceptable THEN propina IS media
IF servicio IS regular AND comida IS excelente THEN propina IS media
IF servicio IS bueno   AND comida IS mala      THEN propina IS media
IF servicio IS bueno   AND comida IS aceptable THEN propina IS alta
IF servicio IS bueno   AND comida IS excelente THEN propina IS alta
```

---

## Estructura del proyecto

```
fuzzy/
├── main.cpp                  # Punto de entrada y casos de prueba
├── ConjuntoDifuso.h/.cpp     # Conjunto difuso con función de pertenencia trapezoidal
├── VariableLinguistica.h/.cpp # Variable lingüística con múltiples conjuntos difusos
├── ReglaDifusa.h/.cpp        # Representación de una regla IF-THEN
├── CargadorVariables.h/.cpp  # Cargador de variables desde archivo de texto
├── BaseConocimiento.h/.cpp   # Base de conocimiento (carga y almacena reglas)
├── MotorInferencia.h/.cpp    # Motor de inferencia Mamdani
├── variables.txt             # Definición de variables y conjuntos difusos
└── reglas.txt                # Reglas difusas en formato IF-THEN
```

---

## Requisitos

- Compilador C++ con soporte para **C++11** o superior (g++, clang++, MSVC)
- Sin dependencias externas — solo biblioteca estándar de C++

---

## Compilación y ejecución

### Linux / macOS

```bash
g++ -std=c++11 -o fuzzy \
    main.cpp \
    ConjuntoDifuso.cpp \
    VariableLinguistica.cpp \
    ReglaDifusa.cpp \
    CargadorVariables.cpp \
    BaseConocimiento.cpp \
    MotorInferencia.cpp

./fuzzy
```

### Windows (PowerShell / CMD)

```powershell
g++ -std=c++11 -o fuzzy.exe `
    main.cpp `
    ConjuntoDifuso.cpp `
    VariableLinguistica.cpp `
    ReglaDifusa.cpp `
    CargadorVariables.cpp `
    BaseConocimiento.cpp `
    MotorInferencia.cpp

.\fuzzy.exe
```

> El ejecutable debe correr desde el mismo directorio donde se encuentran `variables.txt` y `reglas.txt`.

---

## Casos de prueba

Al ejecutar el programa se corren automáticamente 5 casos de prueba:

| Servicio | Comida | Propina (%) esperada |
|----------|--------|----------------------|
| 3.5      | 6.6    | baja-media           |
| 3.0      | 4.0    | baja                 |
| 5.0      | 5.0    | media                |
| 7.0      | 6.0    | media-alta           |
| 9.0      | 9.0    | alta                 |

---

## Personalización

El sistema es completamente configurable sin recompilar. Basta con editar los archivos de texto:

### `variables.txt` — definir variables y conjuntos difusos

```
# Sintaxis:
VARIABLE nombre rangoMin rangoMax
CONJUNTO nombre a b c d
```

Ejemplo:
```
VARIABLE servicio 0 10
CONJUNTO malo     0 0 2 4
CONJUNTO regular  2 4 6 8
CONJUNTO bueno    6 8 10 10
```

### `reglas.txt` — definir reglas

```
# Sintaxis:
IF varEntrada1 IS conjunto1 AND varEntrada2 IS conjunto2 THEN varSalida IS conjuntoSalida
```

Ejemplo:
```
IF servicio IS bueno AND comida IS excelente THEN propina IS alta
```

---

## Arquitectura

```
variables.txt ──► CargadorVariables ──► VariableLinguistica[]
                                              │
reglas.txt    ──► BaseConocimiento  ──► ReglaDifusa[]
                                              │
                              MotorInferencia (Mamdani)
                              ┌───────────────────────┐
                              │ 1. Fuzzificación       │
                              │ 2. Evaluación (MIN)    │
                              │ 3. Agregación (MAX)    │
                              │ 4. Defuzz. (centroide) │
                              └───────────────────────┘
                                              │
                                       propina (%)
```

---

## Autores

Grupo 2 — Introducción a la Inteligencia Artificial  
Pontificia Universidad Javeriana · 2026
