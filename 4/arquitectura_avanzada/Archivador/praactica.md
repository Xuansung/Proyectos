# Práctica de optimización: filtrado de señal sísmica

## Objetivos

1. Diseñar dos filtros que cumplan una misma especificación: uno FIR de fase lineal y uno IIR en
   cascada de secciones de segundo orden.
2. Implementar ambos en C y comprobar que calculan lo mismo que la aplicación de referencia.
3. Medir su coste computacional en ciclos de reloj y reducirlo mediante técnicas de optimización,
   sin alterar el resultado numérico.
4. Explicar las diferencias observadas entre los dos filtros y entre los distintos niveles de
   optimización del compilador.

El objeto evaluable es la medida y su explicación, no el filtrado en sí.

---

## Parte 1. Diseño del filtro

El diseño se realiza en la aplicación `visor_sismos.html`, que se abre con doble clic.

### 1.1 Elegir el evento

El desplegable superior ofrece cuatro registros sísmicos reales de la red del IGN. Conviene
examinarlos antes de decidir: cada uno tiene una relación señal/fondo distinta y una banda distinta.
La pestaña **Espectro (FFT)** y la pestaña **Espectrograma** muestran dónde está la energía; el
cursor del ratón da la frecuencia y el nivel en cualquier punto.

La elección del evento es libre y condiciona todo lo que sigue.

### 1.2 Definir la plantilla

La plantilla es la especificación del filtro: cuatro números que delimitan dos zonas prohibidas en
la respuesta en frecuencia.

| Parámetro | Significado |
|---|---|
| `elimina (Hz)` | Frecuencia hasta la que la señal debe quedar atenuada |
| `pasa (Hz)` | Frecuencia a partir de la cual la señal debe pasar intacta |
| `rizado (dB)` | Variación máxima admitida en la banda de paso |
| `atenua. (dB)` | Atenuación mínima exigida en la banda eliminada |

Las dos frecuencias se eligen a partir del espectro del evento: el microsismo ocupa las frecuencias
bajas y debe eliminarse; la energía del sismo debe conservarse.

Una transición estrecha o una atenuación alta elevan el orden del filtro, y con él el número de
operaciones por muestra. Esa relación es uno de los resultados de la práctica y conviene explorarla.

### 1.3 Diseñar los dos filtros

Con el tipo **FIR** seleccionado, pulsar **Diseñar**. La aplicación calcula un filtro equirrizado
por el método de Parks-McClellan e informa del número de coeficientes obtenido y de la atenuación y
el rizado conseguidos. Si la plantilla no se puede cumplir con el máximo de 255 coeficientes, se
indica cuántos harían falta.

Repetir con el tipo **Biquad**, eligiendo familia Butterworth o Chebyshev I. La aplicación informa
del orden y del número de secciones.

La pestaña **Respuesta del filtro** dibuja la máscara de la plantilla con la respuesta obtenida
encima: permite verificar que la curva no entra en ninguna zona prohibida.

Ambos filtros deben diseñarse con **la misma plantilla**, ya que la comparación posterior carece de
sentido en caso contrario.

### 1.4 Descargar los ficheros

Con el tipo de filtro puesto en **FIR** o **Biquad** —con «Media móvil» no aparece el panel de
diseño— y el filtro ya diseñado, se descargan tres ficheros:

| Botón | Fichero | Qué es |
|---|---|---|
| **Descargar el evento en CSV (señal cruda)** | `<evento>_cuentas.csv` | la entrada del programa. Es el registro completo, no el recorte del zoom |
| **Generar el .h para la práctica en C** | `coeficientes_fir.h` o `coeficientes_biquad.h` | los coeficientes del filtro diseñado, con la plantilla que los originó |
| **Descargar la señal filtrada por la app** | `<evento>_fir_app.csv` o `<evento>_biq_app.csv` | la referencia con la que se contrasta el resultado |

Hacen falta los dos `.h`: se diseña el FIR y se genera el suyo, se cambia a Biquad, se diseña y se
genera el otro. Los `.h` no dependen del evento, pero los dos CSV sí.

Todos los ficheros se dejan en la misma carpeta, junto a los dos programas en C:

```
practica/
├── fir.c
├── biquad.c
├── coeficientes_fir.h
├── coeficientes_biquad.h
└── <evento>_cuentas.csv
```

> Los diseños se pierden al recargar la página. Si se recarga, hay que volver a diseñar antes de
> comparar o de generar ficheros.

---

## Parte 2. Compilación y línea base

Se entregan **dos programas independientes**, uno por filtro:

- `fir.c` — el filtro FIR. Incluye `coeficientes_fir.h`.
- `biquad.c` — la cascada de secciones de segundo orden. Incluye `coeficientes_biquad.h`.

No comparten ningún fichero y se compilan por separado, cada uno en un solo paso. El nombre del CSV
del evento no se pasa como argumento: está escrito dentro de cada programa, debajo de los
`#include`,

```c
#define EVENTO "sismo_20261025_0000259_CFUE_cuentas.csv"
```

de modo que para cambiar de evento se edita esa línea y se vuelve a compilar.

Cada programa lee el CSV, aplica su filtro y escribe el resultado en `<evento>_fir_codigo.csv` o
`<evento>_biq_codigo.csv`, en la misma carpeta.

**Los programas no miden nada.** Instrumentarlos es el primer ejercicio, y de él dependen todos los
resultados posteriores.

### 2.1 La línea base

Debe obtenerse **un ejecutable por cada nivel de optimización** que se vaya a comparar, como mínimo
los cuatro de uso general del compilador, y para cada uno de los dos programas. La elección de las
órdenes de compilación, de los nombres de los ejecutables y de la forma de automatizarlas forma
parte del trabajo; conviene dejarlas registradas para poder repetir las medidas en idénticas
condiciones.

Las cifras obtenidas sin tocar las funciones de filtrado constituyen la línea base: todas las
mejoras posteriores se miden contra ella, y en los mismos niveles de optimización.

---

## Parte 3. Optimización

En cada programa, lo que se optimiza es **una sola función**:

| Fichero | Función |
|---|---|
| `fir.c` | `fir_filtrar` |
| `biquad.c` | `biquad_filtrar` |

Están escritas de la forma más directa posible: son correctas y lentas.

### Reglas

1. No se modifican las firmas de las dos funciones:

   ```c
   void fir_filtrar(const double *x, int n, const double *h, int nh, double *y);
   void biquad_filtrar(const double *x, int n, const double (*sos)[5], int ns, double *y);
   ```

2. El resultado no puede cambiar. Si la salida deja de coincidir con la de la aplicación, la
   optimización ha alterado el cálculo y el filtro es incorrecto.
3. Cada versión se guarda aparte (`fir_v1.c`, `fir_v2.c`, `biquad_v1.c`, …) y se mide por separado,
   en los mismos niveles de optimización que la línea base.

### Técnicas admitidas

Cualquiera, siempre que el resultado no cambie. Qué técnicas se aplican a cada función, por qué, y
qué efecto tiene cada una, es el trabajo.

---

## Parte 4. Verificación del resultado

La comprobación se hace en la aplicación, pestaña **Comparar con mi programa**: se carga el fichero
`<evento>_fir_codigo.csv` o `<evento>_biq_codigo.csv` que el programa escribe y se obtiene la
diferencia muestra a muestra frente a la salida de la aplicación, el error máximo, el instante en
que ocurre y un diagnóstico según dónde se concentra el error.

| Dónde se concentra el error | Causa habitual |
|---|---|
| Solo en los extremos del registro | Tratamiento de los bordes, no el filtro |
| Repartido y grande | El filtro no calcula lo mismo: orden de los coeficientes, signo de los de realimentación |
| Repartido y pequeño | Orden de las sumas, o uso de `float` en lugar de `double` |

El nombre del fichero importa: la aplicación mira si contiene `_fir_` o `_biq_` para saber contra
qué filtro contrastarlo.

Esta comprobación hay que repetirla en cada versión optimizada, no solo en la de partida.

La misma pestaña, en el modo **FIR frente a biquad**, compara los dos filtros de la aplicación entre
sí. Dado que ambos cumplen la misma plantilla, la comparación no indica cuál filtra mejor, sino en
qué se diferencian: el FIR conserva la forma de la llegada por ser de fase lineal, mientras que el
IIR la deforma.

---

## Parte 5. Perfilado

El tiempo o los ciclos que arroje la medida propia dan el coste del filtro, pero no su causa. Para
explicarlo hacen falta los contadores internos del procesador, que un programa no puede leer por sí
solo.

Esta parte persigue dos cosas distintas:

- **Identificar los hotspots**: en qué funciones se consume el tiempo. Aquí se conoce la respuesta
  de antemano —`fir_filtrar` y `biquad_filtrar`—, de modo que sirve para aprender a usar la
  herramienta y para confirmar que la medida propia no deja nada fuera.
- **Identificar el cuello de botella**: qué limita a cada filtro. Un hotspot dice *dónde*; las
  métricas dicen *por qué*, y son las que orientan la optimización.

Las magnitudes que se van a emplear son estas:

| Magnitud | Qué indica |
|---|---|
| Ciclos o tiempo por muestra de cada filtro | Lo que cuesta el filtro, normalizado para poder comparar eventos de distinta duración. |
| Ciclos, instrucciones e IPC | Ciclos de reloj consumidos, instrucciones retiradas, y su cociente: cuántas instrucciones avanza el procesador por ciclo. |
| Fallos de predicción de salto y de caché | Saltos cuyo destino el procesador predijo mal, y accesos que no se resuelven en caché y han de ir a un nivel superior. |
| Reparto del tiempo entre funciones | En qué parte del programa se consume el tiempo. |
| Causa microarquitectónica de los ciclos perdidos | En qué se van los ciclos que no son ejecución útil: espera por memoria, penalizaciones de salto, dependencias. |
| Recuento determinista de instrucciones | Cuántas instrucciones se ejecutan, sin el ruido de la máquina y reproducible entre ejecuciones. |

Interpretar estas magnitudes en cada uno de los dos filtros, y deducir de ellas qué limita a cada
uno, es el objeto de esta parte.

Todos los resultados de esta parte deben contrastarse con la medida propia. No tienen por qué
coincidir, y precisar qué mide cada herramienta es parte del trabajo.

### 5.1 `perf stat`: las métricas

`perf` forma parte de las herramientas del núcleo de Linux:

```
sudo apt install linux-tools-common linux-tools-$(uname -r)
```

```
perf stat -r 5 -e cycles,instructions,branches,branch-misses,cache-references,cache-misses ./<ejecutable>
```

La salida da el IPC calculado y los contadores anteriores, con su desviación entre repeticiones.

`perf stat` mide **el proceso entero**: la lectura del CSV, el filtrado con todas sus repeticiones,
la escritura del fichero de salida y la terminación. La medida propia mide **solo el filtro**. La
primera será bastante mayor; no es una contradicción, y explicarla es parte del ejercicio.

### 5.2 `perf record`: los hotspots

```
perf record -g ./<ejecutable>
perf report --stdio
```

El informe reparte el tiempo entre funciones. En `fir` debe aparecer `fir_filtrar` acaparando casi
todo, y en `biquad`, `biquad_filtrar`; si apareciera otra cosa con un peso apreciable —la lectura
del CSV, por ejemplo—, algo se está midiendo que no corresponde.

Multiplicando ese porcentaje por los ciclos totales de `perf stat` se obtiene una cifra comparable
con la medida propia, teniendo en cuenta cuántas veces ejecuta el programa el filtro.

### 5.3 FlameGraph

Representa el perfil como un gráfico de llamas: cada rectángulo es una función y su anchura, la
proporción de muestras. Se genera a partir de la captura de `perf`:

```
git clone https://github.com/brendangregg/FlameGraph
perf record -F 999 -g ./<ejecutable>
perf script | ./FlameGraph/stackcollapse-perf.pl | ./FlameGraph/flamegraph.pl > perfil.svg
```

El SVG resultante se abre en un navegador y permite ampliar cada rama.

En estos programas el gráfico será casi plano: hay una función hoja y ninguna jerarquía profunda de
llamadas. Su utilidad real aparece en programas con cadenas de llamadas largas, y aquí se emplea
para aprender a producirlo e interpretarlo.

### 5.4 Intel VTune

Analizador de rendimiento de Intel, distribuido gratuitamente dentro del oneAPI Base Toolkit. Ofrece
un análisis de microarquitectura que `perf` no da directamente: reparte los ciclos entre las causas
que los consumen —ejecución útil, espera por memoria, penalizaciones de salto, dependencias—, que es
exactamente la pregunta de esta práctica.

```
vtune -collect hotspots -r resultado_hs ./<ejecutable>
vtune -collect uarch-exploration -r resultado_ua ./<ejecutable>
vtune -report summary -r resultado_hs
```

Los resultados se examinan también con la interfaz gráfica (`vtune-gui`).

Dos advertencias. El análisis de microarquitectura utiliza contadores específicos de Intel: en un
procesador AMD la recolección de hotspots funciona, pero ese análisis no está disponible. Y la
instalación es considerablemente más pesada que la de `perf`.

### 5.5 Valgrind

**`callgrind`** cuenta instrucciones ejecutadas de forma determinista, sin contadores ni permisos:

```
valgrind --tool=callgrind ./<ejecutable>
callgrind_annotate callgrind.out.*
```

Reproducible entre ejecuciones, lo que lo hace cómodo para comparar versiones. No mide tiempo: no
refleja el solapamiento de instrucciones ni el comportamiento real de la caché, de modo que una
versión con menos instrucciones puede resultar más lenta.

**`cachegrind`** simula la jerarquía de caché y la predicción de saltos:

```
valgrind --tool=cachegrind ./<ejecutable>
```

La simulación no reproduce el procesador real, pero permite comparar versiones en igualdad de
condiciones.

**`gprof`** exige compilar con `-pg`, lo que altera el código generado y perturba la medida. Se
desaconseja para este trabajo.

> Las herramientas de Valgrind pueden abortar ante la instrucción `rdtsc`. Quien la haya usado para
> instrumentar la medida, que compile una versión sin ella y perfile esa.

### 5.6 Permisos

`perf` puede requerir permisos de administración. Ante un error de acceso a los contadores:

```
cat /proc/sys/kernel/perf_event_paranoid
sudo sysctl -w kernel.perf_event_paranoid=1
```

El valor se restablece al reiniciar. Sin `sudo`, se recurre a las herramientas de Valgrind, que no
necesitan privilegios.

### 5.7 Qué debe recogerse

| Magnitud | Herramienta |
|---|---|
| Ciclos o tiempo por muestra de cada filtro | la medida propia |
| Ciclos, instrucciones e IPC | `perf stat` |
| Fallos de predicción de salto y de caché | `perf stat` |
| Reparto del tiempo entre funciones | `perf report` o FlameGraph |
| Causa microarquitectónica de los ciclos perdidos | VTune (si el procesador es Intel) |
| Recuento determinista de instrucciones | `callgrind` |

---

## Parte 6. Windows

Los programas se compilan y se ejecutan en Windows, pero **las herramientas de perfilado no están
disponibles por igual**. Conviene decidir el entorno antes de empezar a medir.

> Las indicaciones de esta parte deben verificarse en el equipo propio: dependen de la versión de
> Windows, del procesador y de la configuración de virtualización.

### 6.1 WSL (subsistema de Windows para Linux)

Compila y ejecuta sin cambios: las herramientas de desarrollo de Linux funcionan igual, y una medida
basada en `rdtsc` es válida, ya que es una instrucción de usuario accesible dentro de la máquina
virtual.

**`perf` no sirve para esta práctica en WSL2.** WSL2 ejecuta un núcleo Linux dentro de una máquina
virtual Hyper-V que no expone la unidad de monitorización del procesador. En consecuencia:

| Evento | Disponible en WSL2 |
|---|---|
| `task-clock`, `page-faults`, `context-switches` (software) | Sí |
| `cycles`, `instructions`, IPC (hardware) | No |
| `cache-misses`, `branch-misses` (hardware) | No |

Los eventos de hardware aparecen como `<not supported>`. Son precisamente los que esta práctica
necesita, de modo que **el análisis de cuellos de botella no puede hacerse desde WSL2**.

Sí funcionan `valgrind --tool=callgrind` y `--tool=cachegrind`, que no usan contadores del
procesador sino simulación. Para quien trabaje en WSL, esa es la vía.

### 6.2 Windows nativo

Hay dos caminos para compilar:

- **MSYS2 / MinGW-w64**, que proporciona las herramientas de desarrollo habituales de Linux.
- **Microsoft Visual C++**, compilando desde la línea de órdenes. Quien instrumente la medida con
  `__rdtsc` ha de incluir `<intrin.h>` en lugar de `<x86intrin.h>`. Los niveles de optimización se
  expresan de otra forma: `/Od` equivale aproximadamente a `-O0` y `/O2` a `-O2`; no hay equivalente
  exacto de los cuatro niveles de gcc, lo que conviene indicar al presentar los resultados.

Para el perfilado con contadores del procesador, en Windows nativo:

- **Intel VTune** tiene versión para Windows, instala su propio controlador y accede a los
  contadores. Es la opción equivalente a `perf` para esta práctica.
- **AMD uProf** cumple la misma función en procesadores AMD, también con versión para Windows.
- **Windows Performance Analyzer** permite el muestreo de funciones (hotspots), pero no da con
  comodidad las métricas de microarquitectura.

### 6.3 Resumen por entorno

| Entorno | Medida propia | Hotspots | IPC, caché, saltos |
|---|---|---|---|
| Linux nativo | Sí | `perf`, FlameGraph | `perf stat`, VTune o uProf |
| WSL2 | Sí | `perf record` (software) | **No** |
| Windows nativo | Sí | VTune, uProf, WPA | VTune o uProf |

Si solo se dispone de Windows y no se quiere instalar VTune ni uProf, la alternativa es arrancar
Linux desde un dispositivo USB para la sesión de medida, o realizar esa parte en los equipos del
laboratorio.

---

## Resultados que deben quedar registrados

1. Evento elegido y plantilla utilizada, con su justificación a partir del espectro.
2. Orden y coste computacional de los dos filtros resultantes: coeficientes del FIR, secciones del
   biquad, y número de multiplicaciones y sumas por muestra de cada uno.
3. Tiempo o ciclos consumidos por la función de filtrado, indicando con qué contador se obtuvieron,
   cuántas repeticiones se hicieron y qué valor de ellas se presenta.
4. Una tabla con una fila por versión y nivel de optimización, y una columna para cada una de
   estas nueve magnitudes: versión, nivel, técnica introducida, ciclos por muestra, ciclos,
   instrucciones, IPC, fallos de salto y fallos de caché. La versión de referencia ocupa las
   primeras filas, con la columna de técnica vacía.
5. Explicación de las anomalías observadas, en particular de los casos en que un nivel de
   optimización superior no mejora al anterior.
6. Para cada versión, el error máximo frente a la salida de la aplicación, obtenido al cargarla en
   la pestaña «Comparar con mi programa».