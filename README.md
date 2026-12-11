# Smart_Scheduler_Valerya

Generador de horarios académicos sin conflictos mediante **backtracking recursivo**.
COMP4017 — Análisis de Algoritmos · Proyecto final · 10 de Diciembre de 2026

**Valerya Rivera Diaz - 802-22-0798**

---

## Descripción

El programa recibe un conjunto de cursos, cada uno con varias secciones, y encuentra **todas** las
combinaciones que permiten matricular exactamente una sección de cada curso sin conflictos de horario.
Para cada ejecución muestra el total de horarios válidos, al menos cinco horarios, cuando existen, y las
estadísticas de la búsqueda: opciones intentadas, podas por conflicto y llamadas recursivas. Si no existe
ningún horario válido, lo indica.

La búsqueda está implementada a mano, sin bibliotecas de satisfacción de restricciones. El código y la
salida del programa están en inglés.

## Lenguaje y requisitos

- **C++** (compila con C++11, C++14 y C++17; probado con g++ 13.3).
- Un compilador de C++: `g++` (Linux, macOS o MinGW en Windows) o el de Visual Studio (`cl`).
- `make` es opcional.

## Estructura del proyecto

```
smart_scheduler/
├── main.cpp                 aplicación de consola: menú y argumentos
├── scheduler.h              estructuras (Section, Course) y clase Scheduler
├── scheduler.cpp            carga del CSV, detección de conflictos y backtracking
├── Makefile                 compilación opcional con make
├── data/
│   ├── smart_scheduler_ejemplo.csv        caso 1: conjunto base, 5 cursos con 3 secciones cada uno
│   ├── smart_scheduler_sin_solucion.csv   caso 2: sin solución
│   ├── caso3_consecutivos.csv             caso 3: intervalos consecutivos
│   ├── caso4_dias_distintos.csv           caso 4: misma hora, días distintos
│   ├── caso5_solapamiento.csv             caso 5: solapamiento parcial
│   └── three_courses_trace.csv            primeros 3 cursos, para el trazado manual
├── output_casos_de_prueba.txt   salida real de los 5 casos de prueba
├── output_full_trace.txt        traza recursiva completa de los datos base
├── Informe_Smart_Scheduler.pdf
└── README.md
```

> **Importante:** los archivos CSV deben estar dentro de la carpeta `data/`, y el programa debe
> ejecutarse desde la carpeta `smart_scheduler/` (o desde una subcarpeta de compilación). Si no
> encuentra los datos, muestra `Could not open data/...`.

## Compilar

**Con g++ (Linux, macOS o Windows con MinGW):**

```bash
g++ -std=c++17 -O2 -o smart_scheduler main.cpp scheduler.cpp
```

**Con make:**

```bash
make          # compila smart_scheduler
make run      # compila y abre el menú
make clean    # borra el ejecutable
```

**Con Visual Studio en Windows** (abrir *Developer Command Prompt for VS* y entrar a la carpeta del proyecto):

```
cl /EHsc main.cpp scheduler.cpp /Fe:smart_scheduler.exe
```

**Nota:** compilar solo los `.cpp` indicados. No incluir los `.csv` en el comando de compilación: el
enlazador intentaría leerlos como código (`file format not recognized`).

## Ejecutar

**Menú interactivo:**

```bash
./smart_scheduler            # en Windows: smart_scheduler.exe
```

```
SMART SCHEDULER - Menu
  1) Base data (smart_scheduler_ejemplo.csv)
  2) No-solution case (smart_scheduler_sin_solucion.csv)
  3) Load another CSV file
  4) Base data with recursive trace
  5) Base data showing ALL schedules
  0) Exit
```

| Opción | Qué hace |
|---|---|
| 1 | Ejecuta los datos base: total de horarios, 5 horarios y estadísticas |
| 2 | Ejecuta el caso sin solución |
| 3 | Pide la ruta de otro archivo CSV y lo ejecuta |
| 4 | Ejecuta los datos base imprimiendo la traza recursiva |
| 5 | Ejecuta los datos base mostrando los 52 horarios |
| 0 | Salir |

**Con argumentos:**

```bash
./smart_scheduler data/smart_scheduler_ejemplo.csv              # muestra 5 horarios
./smart_scheduler data/smart_scheduler_ejemplo.csv -n 52        # muestra todos
./smart_scheduler data/smart_scheduler_sin_solucion.csv         # caso sin solución
./smart_scheduler data/three_courses_trace.csv --trace          # traza de 3 cursos
```

## Formato del CSV

```
curso,seccion,dias,inicio,fin
COMP3010,010,LW,08:00,09:15
```

| Campo | Descripción |
|---|---|
| `curso` | Código del curso |
| `seccion` | Número de sección |
| `dias` | `L` lunes, `M` martes, `W` miércoles, `J` jueves, `V` viernes (p. ej. `LW`, `MJ`, `V`) |
| `inicio`, `fin` | Hora en formato 24 h `HH:MM` |

Se aceptan archivos separados por comas o por punto y coma.

## Cómo funciona

- **Conflictos:** dos secciones chocan si comparten al menos un día y sus intervalos se solapan. Los
  intervalos son semiabiertos `[inicio, fin)`, así que una clase que termina a las 10:00 no choca con
  otra que empieza a las 10:00.
- **Backtracking** (`Scheduler::backtrack(i)`): en el nivel `i` se prueba cada sección del curso `i`.
  Si choca con alguna sección ya elegida, se **poda** esa rama. Si no, se agrega al horario parcial,
  se llama recursivamente para el curso `i + 1` y al volver se quita (**retroceso**). Cuando `i` es
  igual al número de cursos (**caso base**), el horario está completo y se guarda como solución.

## Muestra real de la salida

**Datos base** (opción 1):

```
==================================================
SMART SCHEDULER
==================================================
File: data/smart_scheduler_ejemplo.csv
Data: 5 courses, 15 sections
  COMP3010: 3 sections
  MATE3171: 3 sections
  FISI3171: 3 sections
  INGL3102: 3 sections
  QUIM3131: 3 sections
Possible complete combinations, no pruning: 243
--------------------------------------------------
Valid schedules: 52

Schedule 1:  [verified: OK]
  COMP3010-010   LW  08:00-09:15
  MATE3171-020   MJ  10:30-11:45
  FISI3171-020   LW  10:00-11:15
  INGL3102-030   V   10:00-12:30
  QUIM3131-010   LW  13:30-14:45

Schedule 2:  [verified: OK]
  COMP3010-010   LW  08:00-09:15
  MATE3171-020   MJ  10:30-11:45
  FISI3171-020   LW  10:00-11:15
  INGL3102-030   V   10:00-12:30
  QUIM3131-020   MJ  08:00-09:15

  ... (schedules 3 to 5) ...

(... 47 more schedules not shown)
--------------------------------------------------
Options attempted:     177
Conflict prunes:       67
Recursive calls:       111
==================================================
```

**Caso sin solución** (opción 2):

```
==================================================
SMART SCHEDULER
==================================================
File: data/smart_scheduler_sin_solucion.csv
Data: 2 courses, 2 sections
  COMP3010: 1 sections
  MATE3171: 1 sections
Possible complete combinations, no pruning: 1
--------------------------------------------------
No valid schedule exists, every combination has a conflict.
Valid schedules: 0
--------------------------------------------------
Options attempted:     2
Conflict prunes:       1
Recursive calls:       2
==================================================
```

**Inicio de la traza recursiva** (`data/three_courses_trace.csv --trace`):

```
Search trace:
+ COMP3010-010
  x MATE3171-010 conflicts with COMP3010-010 -> prune
  + MATE3171-020
    x FISI3171-010 conflicts with MATE3171-020 -> prune
    + FISI3171-020
      SOLUTION #1: COMP3010-010 MATE3171-020 FISI3171-020
    < backtrack: remove FISI3171-020
    + FISI3171-030
```

`+` = se elige la sección, `x` = poda por conflicto, `<` = retroceso. La sangría indica el nivel de la recursión.

## Significado de las estadísticas

| Contador | Significado |
|---|---|
| **Options attempted** (opciones intentadas) | Cada vez que una sección se considera candidata para el curso del nivel actual |
| **Conflict prunes** (podas por conflicto) | Intentos rechazados porque la sección choca con una ya elegida; se descarta esa rama completa |
| **Recursive calls** (llamadas recursivas) | Invocaciones de `Scheduler::backtrack` |

Siempre se cumple `attempts = prunes + calls − 1`, porque cada intento que no se poda produce exactamente una llamada nueva.

## Casos de prueba

Los cinco casos obligatorios se ejecutan con el mismo programa, cada uno con su archivo de datos:

```bash
./smart_scheduler data/smart_scheduler_ejemplo.csv
./smart_scheduler data/smart_scheduler_sin_solucion.csv
./smart_scheduler data/caso3_consecutivos.csv
./smart_scheduler data/caso4_dias_distintos.csv
./smart_scheduler data/caso5_solapamiento.csv
```

| # | Caso | Datos | Esperado | Obtenido |
|---|---|---|---|---|
| 1 | Datos base | `smart_scheduler_ejemplo.csv` | 52 horarios sin conflictos | 52; los horarios mostrados salen `verified: OK` |
| 2 | Sin solución | `smart_scheduler_sin_solucion.csv` | 0 horarios | 0 y el mensaje `No valid schedule exists` |
| 3 | Intervalos consecutivos: 09:00–10:00 y 10:00–11:00, lunes | `caso3_consecutivos.csv` | Sin conflicto | 1 horario válido (0 podas) |
| 4 | Días distintos: 09:00–10:00 en LW y en MJ | `caso4_dias_distintos.csv` | Sin conflicto | 1 horario válido (0 podas) |
| 5 | Solapamiento parcial: 09:00–10:00 y 09:30–10:30, lunes | `caso5_solapamiento.csv` | Conflicto | 0 horarios (1 poda) |

En los casos 3 a 5 hay dos cursos con una sección cada uno: si el programa encuentra 1 horario, las
secciones no chocan; si encuentra 0, chocan. La salida completa de los cinco casos está en
`output_casos_de_prueba.txt`.

## Resultados principales

| Datos | Combinaciones completas | Horarios válidos | Opciones intentadas | Podas |
|---|---|---|---|---|
| Datos base (5 cursos) | 243 | 52 | 177 | 67 |
| Tres cursos (trazado) | 27 | 16 | 36 | 9 |
| Sin solución | 1 | 0 | 2 | 1 |

El análisis completo del algoritmo, el trazado manual y la complejidad están en `Smart_Scheduler_Rivera_Diaz_Valerya.pdf`.


