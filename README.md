# Automatización con Makefiles

---

## ¿Qué es este proyecto y cómo se usa?
Cuando programamos sistemas complejos, el código se divide en múltiples archivos. Compilarlos a mano uno por uno en la terminal es tedioso y propenso a errores. Un **Makefile** es un archivo de automatización que le enseña a la computadora la "receta" exacta para construir nuestro programa con un solo comando.

### Requisitos previos para probar este repositorio
Para que cualquier persona pueda ejecutar los proyectos de esta carpeta, necesita:
1. Una terminal de comandos (Git Bash, WSL, Linux, o PowerShell en Windows).
2. El compilador de C/C++ instalado (`gcc` o `g++`).
3. La herramienta `make` instalada.

---

## 1. Proyecto Propio: Calculadora Modular (Creación y Análisis)

### Descripción de la Arquitectura
Para demostrar el poder de la automatización, se desarrolló una calculadora interactiva "a prueba de errores". A diferencia de un programa básico de un solo archivo, este proyecto imita la arquitectura de la industria al dividirse en módulos:
* `operaciones.h`: El "índice" que declara las herramientas matemáticas (sumar, restar, etc.).
* `operaciones.c`: El "motor" que contiene la lógica matemática real.
* `main.c`: La "interfaz" que interactúa con el usuario y valida que no ingrese letras o intente dividir entre cero.
* `Makefile`: El "director de orquesta" que sabe cómo unir todo lo anterior.

### Instrucciones paso a paso (Cómo usarlo)
Abre tu terminal en la carpeta de este proyecto y usa los siguientes comandos:

1. **`make`** -> Lee los archivos `.c`, los traduce a código máquina (archivos `.o`) y los une en un programa llamado `calculadora` (o `calculadora.exe` en Windows).
2. **`make run`** -> Inicia la calculadora para que interactúes con ella.
3. **`make help`** -> Muestra un menú de ayuda integrado.
4. **`make clean`** -> Borra los archivos temporales generados y el ejecutable, dejando la carpeta completamente limpia.

### ¿Por qué se utilizó un Makefile aquí? (Justificación)
El mayor beneficio de este proyecto propio es la **compilación incremental**. Si el día de mañana modificamos la fórmula de la división en `operaciones.c`, al escribir `make`, el sistema es lo suficientemente inteligente para compilar *únicamente* `operaciones.c` y reutilizar el `main.o` que ya existía. Esto, en proyectos con miles de archivos, ahorra horas de procesamiento. Además, el `Makefile` fue diseñado con condicionales para ser **Multiplataforma** (funciona igual en Windows y Linux).

---

# 1. Análisis del Makefile de Ejemplo (Proyecto "julia")

### ¿Qué es este proyecto y qué hace exactamente?
El repositorio de clase incluye un proyecto llamado `julia`. A diferencia de un programa común que solo imprime texto en la terminal, este proyecto genera un **Fractal de Julia** (una figura matemática compleja y altamente detallada). 

Para lograr crear esta imagen partiendo de código puro, el sistema ejecuta un **flujo de trabajo (pipeline) de tres fases distintas**:
1. **Fase Matemática (C++):** Un programa hace millones de cálculos sobre números complejos y guarda los resultados crudos en un archivo de texto.
2. **Fase Gráfica (Gnuplot):** Una herramienta independiente lee ese archivo de texto y convierte los números en píxeles de colores.
3. **Fase Visual (Sistema Operativo):** Se invoca al visor de imágenes nativo para mostrarle el resultado final al usuario.

### Explicación detallada del código (Cómo el Makefile dirige la orquesta)
Coordinar tres programas distintos a mano tomaría mucho tiempo. El `Makefile` automatiza este pipeline resolviendo el siguiente árbol de dependencias:

* **Variables Inteligentes:**
  * Define `CXX = g++` (el compilador) y `CXXFLAGS = -std=c++23 -O3`. Ese `-O3` es crucial: le exige al compilador el nivel 3 de optimización para que los cálculos matemáticos del fractal se hagan a máxima velocidad.
  * Genera nombres dinámicos. A partir de `GP = julia_set.gp`, deduce automáticamente que los archivos generados se llamarán `julia_set.txt` y `julia_set.png`.
* **La Regla Maestra (`all: run plot open`):**
  Cuando el usuario teclea `make`, el sistema evalúa que necesita completar estos tres pasos en estricto orden:
  1. **`run`:** Primero revisa si existe el ejecutable `julia`. Si no, usa reglas genéricas (`%.o: %.cpp`) para compilar y enlazar el código. Luego, lo ejecuta (`./julia`). Esto desencadena la *Fase Matemática*.
  2. **`plot`:** Toma los datos numéricos recientes (`$(TXT)`) y ejecuta `gnuplot`. Gnuplot sigue las instrucciones de graficación y renderiza físicamente la imagen `julia_set.png` (*Fase Gráfica*).
  3. **`open`:** Invoca el comando `xdg-open` para abrir la imagen de forma automática (*Fase Visual*).

### Reporte de Resultados de Ejecución
Al ejecutar el comando `make` partiendo de una carpeta limpia, el programa reporta en la terminal lo siguiente:

1. **Mensaje `Compiling`:** La terminal ejecuta `g++` sobre `main.cpp`. Físicamente, nace el archivo `main.o` en nuestra carpeta.
2. **Mensaje `Linking`:** Une las piezas y físicamente aparece el archivo binario `julia` (el ejecutable).
3. **Mensaje `RUN`:** Se ejecuta `./julia`. La terminal procesa por unos instantes y físicamente se crea el archivo `julia_set.txt` lleno de coordenadas matemáticas.
4. **Mensaje `Plot`:** La terminal llama a `gnuplot`. Físicamente se dibuja la imagen `julia_set.png`.
5. **Mensaje `Open`:** El sistema despliega mágicamente una ventana emergente mostrando el fractal a todo color.

**Conclusión del resultado:** La ejecución fue exitosa. Se comprobó empíricamente que una tarea que tomaría 5 comandos manuales distintos, abrir 3 programas diferentes y buscar archivos manualmente, se redujo a escribir 4 letras (`make`). El sistema infirió correctamente el orden lógico de construcción (no intentó graficar antes de generar los datos).