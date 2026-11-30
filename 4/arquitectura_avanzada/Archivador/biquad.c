/* ============================================================================
 * biquad.c — cascada de secciones de 2º orden sobre un evento sísmico.
 *
 * Lee el CSV del evento que escribe el visor, aplica la cascada cuyas
 * secciones están en coeficientes_biquad.h, y escribe la salida en
 * <evento>_biq_codigo.csv, que es el nombre que el visor reconoce para
 * compararla con la suya.
 *
 * El evento se elige en la línea EVENTO de aquí abajo: se escribe el nombre
 * del CSV descargado del visor y se vuelve a compilar.
 *
 * Compilación:
 *     gcc -o biquad biquad.c -lm
 *
 * Las opciones de compilación son parte de lo que hay que estudiar: sin
 * ninguna, gcc compila con -O0.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "coeficientes_biquad.h"

/* El fichero del evento, descargado del visor. Tiene que estar en la misma
   carpeta que este programa. */
#define EVENTO "sismo_20260522_0000151_EOSO_cuentas.csv"

#define MAX_MUESTRAS 4000000

/* ---------------------------------------------------------------------------
 * Cascada de secciones de 2º orden en forma directa II transpuesta.
 * sos[s] = { b0, b1, b2, a1, a2 }, con a0 = 1. El estado arranca a cero.
 * 5 multiplicaciones y 4 sumas por sección y muestra.
 *
 * La muestra i depende de la i-1 a través del estado, y la sección s depende
 * de la s-1.
 * ------------------------------------------------------------------------- */
void biquad_filtrar(const double *x, int n, const double (*sos)[5], int ns, double *y)
{
    double z[16][2];                       /* tope de 8 secciones, con margen */
    for (int s = 0; s < ns; s++) { 
        z[s][0] = 0.0; 
        z[s][1] = 0.0; 
    }
    for (int i = 0; i < n; i++) {
        double v = x[i];
        for (int s = 0; s < ns; s++) {
            double b0 = sos[s][0], b1 = sos[s][1], b2 = sos[s][2];
            double a1 = sos[s][3], a2 = sos[s][4];
            double o  = b0 * v + z[s][0];
            z[s][0]   = b1 * v - a1 * o + z[s][1];
            z[s][1]   = b2 * v - a2 * o;
            v = o;
        }
        y[i] = v;
    }
}

/* El CSV del visor es una columna de números, uno por línea. */
static double *leer_csv(const char *ruta, int *n)
{
    FILE *f = fopen(ruta, "r");
    if (!f) { fprintf(stderr, "No puedo abrir %s\n", ruta); return NULL; }
    double *v = malloc(MAX_MUESTRAS * sizeof(double));
    char linea[256];
    int c = 0;
    while (c < MAX_MUESTRAS && fgets(linea, sizeof linea, f)) {
        char *fin;
        double d = strtod(linea, &fin);
        if (fin != linea) v[c++] = d;
    }
    fclose(f);
    *n = c;
    return v;
}

/* <evento>_biq_codigo.csv, al lado de su pareja <evento>_biq_app.csv. */
static void nombre_salida(const char *csv, char *dst, size_t n)
{
    const char *b = strrchr(csv, '/');
    b = b ? b + 1 : csv;
    char base[256];
    size_t i = 0;
    while (b[i] && b[i] != '.' && i < sizeof base - 1) { base[i] = b[i]; i++; }
    base[i] = '\0';
    size_t L = strlen(base);
    if (L > 8 && strcmp(base + L - 8, "_cuentas") == 0) base[L - 8] = '\0';
    snprintf(dst, n, "%s_biq_codigo.csv", base);
}

static void escribir(const char *ruta, const double *y, int n)
{
    FILE *f = fopen(ruta, "w");
    if (!f) { fprintf(stderr, "No puedo escribir %s\n", ruta); return; }
    for (int i = 0; i < n; i++) fprintf(f, "%.10g\n", y[i]);
    fclose(f);
}

int main(void)
{
    int n = 0;
    double *x = leer_csv(EVENTO, &n);
    if (!x || n < 2) { fprintf(stderr, "CSV vacío o ilegible\n"); return 1; }
    double *y = malloc((size_t)n * sizeof(double));

    printf("Evento: %s · %d muestras · fs = %.1f Hz · cascada de %d secciones\n",
           EVENTO, n, FS_HZ, BIQ_S);

    biquad_filtrar(x, n, BIQ_SOS, BIQ_S, y);

    char nom[320];
    nombre_salida(EVENTO, nom, sizeof nom);
    escribir(nom, y, n);
    printf("Salida escrita en %s\n", nom);

    free(x); free(y);
    return 0;
}
