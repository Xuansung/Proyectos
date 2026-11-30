/* ============================================================================
 * coeficientes_biquad.h — GENERADO POR EL VISOR DE SISMOS
 * No editar a mano: si cambia un coeficiente, el filtro deja de ser el diseñado.
 *
 * Filtro    : IIR Chebyshev I en cascada de biquads
 * Plantilla : paso alto · elimina 1 Hz · pasa 3 Hz · rizado 1 dB · atenuacion 40 dB
 * Muestreo  : 100 Hz
 * Conseguido: atenuacion 49.45 dB · rizado 1.000 dB
 * Evento    : sismo_20260522_0000151_EOSO
 * ========================================================================== */
#ifndef COEFICIENTES_BIQUAD_H
#define COEFICIENTES_BIQUAD_H

#ifndef FS_HZ
#define FS_HZ 100.0
#endif
#define BIQ_S 2
/* cada fila: b0, b1, b2, a1, a2   (a0 = 1) */
static const double BIQ_SOS[BIQ_S][5] = {
  { 2.40407538846364038e-1, -4.80815077692728077e-1, 2.40407538846364038e-1, -1.91338773540831486e+0, 9.48366525712443509e-1 },
  { 2.84074180931857567e+0, -5.68148361863715134e+0, 2.84074180931857567e+0, -1.53662873626070828e+0, 6.38162653495951804e-1 },
};
#define BIQ_SUMA_ESPERADA -2.32986055352500796e+8

/* Suma de comprobacion: sum_i  y[i] * ((i % 1021) + 1)  sobre el evento de arriba.
 * JavaScript y C no dan bit a bit lo mismo, asi que se compara con tolerancia relativa. */
#ifndef SUMA_TOLERANCIA
#define SUMA_TOLERANCIA 1e-9
#endif

#endif
