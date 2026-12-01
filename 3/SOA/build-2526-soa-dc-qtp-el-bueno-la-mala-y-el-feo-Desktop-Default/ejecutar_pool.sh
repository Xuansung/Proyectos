#!/bin/bash

# Nombre del archivo de salida
ARCHIVO_RESULTADOS="resultados_threadpool.txt"

# Limpiar el archivo si ya existe
> $ARCHIVO_RESULTADOS

echo "Iniciando pruebas con ThreadPool (FIFO)..."
echo "Resultados guardados en: $ARCHIVO_RESULTADOS"
echo "------------------------------------------"

# Bucle del 1 al 10
for i in {1..100}
do
    echo "Ejecutando con -p $i..."
    
    # Ejecutamos el comando con sudo
    # 2>&1 redirige errores a la salida estándar (por si qDebug sale por stderr)
    # tail -n 1 coge solo la última línea
    # >> añade el resultado al archivo
    sudo ./MiProyecto --rf -p $i 2>&1 | tail -n 1 >> $ARCHIVO_RESULTADOS
done

echo "------------------------------------------"
echo "Pruebas finalizadas. Contenido de $ARCHIVO_RESULTADOS:"
cat $ARCHIVO_RESULTADOS
