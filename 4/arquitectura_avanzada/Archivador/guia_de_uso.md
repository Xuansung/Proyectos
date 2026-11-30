# Guía de uso · los programas `fir` y `biquad`

La práctica usa dos herramientas: el **visor**, que prepara los datos y
sirve de referencia, y los dos **programas en C**, que son lo que se
optimiza. Esta guía dice qué fichero sale de dónde y en qué orden.

El recorrido completo es este:

```
aula virtual  ──►  fir.c, biquad.c
visor         ──►  la señal, los coeficientes, la referencia
            ejecutar el programa
visor         ◄──  la salida del programa, para compararla
```

## 1. Lo que se descarga del aula virtual

| fichero | qué es |
|---|---|
| `fir.c` | filtro FIR. Uno de los dos programas que se optimizan |
| `biquad.c` | cascada de secciones de 2º orden. El otro |
| `guia_de_uso.md` | este documento |

Los dos programas son independientes: no comparten nada y cada uno incluye
solo su fichero de coeficientes.

## 2. Lo que se descarga del visor

Tres ficheros, con el evento ya cargado. Los tres botones están en el panel
izquierdo, en la sección **Filtro**.

**Antes de nada, el tipo de filtro.** Arriba, en «Tipo de filtro», hay que
elegir **FIR** o **Biquad**. Con «Media móvil» no aparece el panel de
diseño y no se puede generar el fichero de coeficientes.

| nº | botón | fichero que descarga | qué es |
|---|---|---|---|
| 1 | «Descargar el evento en CSV (señal cruda)» | `<evento>_cuentas.csv` | la entrada del programa. Es la señal completa, no el recorte del zoom |
| 2 | «Generar el .h para la práctica en C» | `coeficientes_fir.h` o `coeficientes_biquad.h` | los coeficientes del filtro diseñado |
| 3 | «Descargar la señal filtrada por la app» | `<evento>_fir_app.csv` o `<evento>_biq_app.csv` | la referencia con la que se compara al final |

El botón 2 está debajo de «Diseñar», y hay que diseñar el filtro antes: si
no, avisa de que todavía no hay diseño. Los botones 1 y 3 están más abajo,
bajo el rótulo «Descargas para la práctica en C».

Para trabajar con los dos filtros hacen falta los dos `.h`: se diseña el
FIR y se genera el suyo, se cambia a Biquad, se diseña y se genera el otro.

Todo va en la misma carpeta, junto a los dos `.c`:

```
practica/
├── fir.c
├── biquad.c
├── coeficientes_fir.h
├── coeficientes_biquad.h
└── sismo_20261025_0000259_CFUE_cuentas.csv
```

**El `.h` y el CSV tienen que ser del mismo evento.** El `.h` lleva escrito
en su cabecera la plantilla del filtro y la frecuencia de muestreo. Si el
filtro se rediseña en el visor, hay que volver a generarlo.

## 3. Ejecutar el programa

El nombre del CSV se escribe **dentro del programa**, en la línea que hay
debajo de los `#include`:

```c
#define EVENTO "sismo_20261025_0000259_CFUE_cuentas.csv"
```

Para filtrar otro evento se cambia ese nombre y se vuelve a compilar. El
programa no recibe argumentos.

Al ejecutarse escribe por pantalla el evento, el número de muestras, la
frecuencia de muestreo y el tamaño del filtro, y deja el resultado en un
fichero, en la misma carpeta:

| programa | fichero que escribe |
|---|---|
| `fir` | `<evento>_fir_codigo.csv` |
| `biquad` | `<evento>_biq_codigo.csv` |

El nombre se construye a partir del CSV de entrada, quitándole el
`_cuentas` final.

## 4. Lo que se sube al visor para comparar

Pestaña **«Comparar con mi programa»**, botón **«Cargar la salida de mi
programa (CSV)»**. Se sube el fichero que acaba de escribir el programa:

- `<evento>_fir_codigo.csv`, con el filtro FIR seleccionado en el visor.
- `<evento>_biq_codigo.csv`, con Biquad seleccionado.

Arriba aparecen las dos salidas superpuestas —la de la app y la del
programa— y abajo, la diferencia entre ambas, que es lo que dice **dónde**
y **cuánto** difieren. Si el programa está bien, la diferencia es plana y
del orden del redondeo.

El nombre del fichero importa: el visor mira si contiene `_fir_` o `_biq_`
para saber contra qué filtro contrastarlo. Si al renombrarlo se pierde esa
parte, no puede identificarlo.

## 5. Si algo no sale

| síntoma | causa |
|---|---|
| no aparece el botón «Generar el .h» | el tipo de filtro es «Media móvil»: hay que elegir FIR o Biquad |
| `coeficientes_fir.h: No such file or directory` | el `.h` no está en la misma carpeta que el `.c`, o no se ha generado todavía en el visor |
| `No puedo abrir <fichero>.csv` | el nombre de la línea `EVENTO` no coincide con el del fichero descargado, o el CSV está en otra carpeta |
| `CSV vacío o ilegible` | el fichero no es el de la señal cruda |
| la salida no se parece a la del visor | el `.h` y el CSV son de eventos distintos, o el filtro se rediseñó después de generar el `.h` |
| el visor no reconoce el CSV de salida | el nombre perdió el `_fir_` o el `_biq_` |
