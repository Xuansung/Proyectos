/* ============================================================================
 * fir.c — FIR de fase lineal sobre un evento sísmico.
 *
 * Lee el CSV del evento que escribe el visor, aplica el filtro cuyos
 * coeficientes están en coeficientes_fir.h, y escribe la salida en
 * <evento>_fir_codigo.csv, que es el nombre que el visor reconoce para
 * compararla con la suya.
 *
 * El evento se elige en la línea EVENTO de aquí abajo: se escribe el nombre
 * del CSV descargado del visor y se vuelve a compilar.
 *
 * Compilación:
 *     gcc -o fir fir.c -lm
 *
 * Las opciones de compilación son parte de lo que hay que estudiar: sin
 * ninguna, gcc compila con -O0.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "coeficientes_fir.h"

/* El fichero del evento, descargado del visor. Tiene que estar en la misma
   carpeta que este programa. */
#define EVENTO "sismo_20260522_0000151_EOSO_cuentas.csv"

#define MAX_MUESTRAS 4000000

/* ---------------------------------------------------------------------------
 * FIR centrado: y[i] = suma_k h[k] * x[i + L - k], con L = (nh-1)/2. Fuera del
 * registro se considera que la señal vale cero. Centrarlo compensa el retardo
 * del filtro, de modo que y[i] corresponde al mismo instante que x[i].
 *
 * nh multiplicaciones y nh-1 sumas por muestra de salida.
 * ------------------------------------------------------------------------- */
void fir_filtrar(const double *x, int n, const double *h, int nh, double *y)
{
    const int L = (nh - 1) >> 1;
    int i;
    //sobra izquierda
    for (i = 0; i < L; i++) {
        double s = 0.0;
        for (int k = 0; k < i + L + 1; k++) { 
            s += h[k] * x[i + L - k];
        }
        y[i] = s;
    }
    // centro
    for (i = L; i + 3 < n - L; i += 4) {
        double s0 = 0.0;
        double s1 = 0.0;
        double s2 = 0.0;
        double s3 = 0.0;
        double h_curr = h[0];
        double x0_curr = x[i + L ];
        double x1_curr = x[i + L + 1];
        double x2_curr = x[i + L + 2];
        double x3_curr = x[i + L + 3];

        for(int k = 1; k < nh;k++) {
            double h_next = h[k];
            double x0_next = x[i + L - k];
            double x1_next = x[i + L - k +1];
            double x2_next = x[i + L - k +2];
            double x3_next = x[i + L - k +3];
                
            s0 += x0_curr * h_curr;
            s1 += x1_curr * h_curr;
            s2 += x2_curr * h_curr;
            s3 += x3_curr * h_curr;

            h_curr = h_next;
            x0_curr = x0_next;
            x1_curr = x1_next;
            x2_curr = x2_next;
            x3_curr = x3_next;
        }
        s0 += x0_curr * h_curr;
        s1 += x1_curr * h_curr;
        s2 += x2_curr * h_curr;
        s3 += x3_curr * h_curr;
        y[i] = s0;
        y[i + 1] = s1;
        y[i + 2] = s2;
        y[i + 3] = s3;
    }
    for (; i < n - L; i++) {
        double s = 0.0;
        for (int k = 0; k < nh; k++) { 
            s += h[k] * x[i + L - k];
        }
        y[i] = s;
    }
    // sobra derecha
    for (int i = n - L ; i < n; i++) {
        double s = 0.0;
        for (int k = i + L - n + 1 ; k < nh; k++) { 
            s += h[k] * x[i + L - k];
        }
        y[i] = s;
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

/* <evento>_fir_codigo.csv, al lado de su pareja <evento>_fir_app.csv. */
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
    snprintf(dst, n, "%s_fir_codigo.csv", base);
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

    printf("Evento: %s · %d muestras · fs = %.1f Hz · FIR de %d coeficientes\n",
           EVENTO, n, FS_HZ, FIR_N);

    fir_filtrar(x, n, FIR_H, FIR_N, y);

    char nom[320];
    nombre_salida(EVENTO, nom, sizeof nom);
    escribir(nom, y, n);
    printf("Salida escrita en %s\n", nom);

    free(x); free(y);
    return 0;
}
