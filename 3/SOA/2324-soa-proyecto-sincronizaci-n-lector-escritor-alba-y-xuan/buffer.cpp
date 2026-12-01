#include "buffer.h"
#include <QDebug>

Buffer::Buffer(int maxSize, int totalReaders, int read_writeCount) : maxSize(maxSize), totalReaders(totalReaders),front(0),
    rear(0), activeReaders(0), waitingWriters(0), activeWriters(0), itemsAvailable(0), readersReadCurrent(0),
    maxWrites(read_writeCount), totalWrites(0){

    queue = new int[maxSize];  // Inicializa el buffer
}


std::pair<int, int> Buffer::read(int readerId) { // Asume que ahora pasas un ID de lector a read
    QMutexLocker locker(&mutex);
    // TODO: Completar la condición para que los lectores esperen adecuadamente.
    while (itemsAvailable == 0 || readersWhoReadCurrent.count(readerId) || activeWriters > 0) {
        canRead.wait(&mutex);
    }
    ++activeReaders;
    // TODO: Implementar la lógica para leer del buffer.
    int num = queue[front]; 
    int readPosition = front;

    // TODO: Actualizar el estado para reflejar que este lector ha leído el elemento.
    // HINT: Puede necesitar actualizar 'readersWhoReadCurrent' y 'readersReadCurrent'.
    readersWhoReadCurrent.insert(readerId);
    ++readersReadCurrent;

    if (readersReadCurrent == totalReaders) {

        // TODO: Actualizar el estado de las variables una vez se han leído todos los elementos
        // HINT: Puede necesitar actualizar el 'front', 'readersWhoReadCurrent' y 'readersReadCurrent'.
        front = (front + 1) % maxSize;
        readersReadCurrent = 0;
        for (int i = 0; i < totalReaders; ++i) {
            readersWhoReadCurrent.clear();
        }


        --itemsAvailable; // Disminuye los ítems disponibles tras todos los lectores haber leído.
        canWrite.wakeOne(); // Permite a los escritores escribir si están esperando.
    }

    --activeReaders;
    if (activeReaders == 0) {
        canRead.wakeAll(); // Despierta a los lectores restantes si aún no han leído el elemento actual.
    }
    return {num, readPosition};
}


int Buffer::write(int num) {
    QMutexLocker locker(&mutex);
    // TODO: Completar las condiciones para que los escritores esperen adecuadamente.
    while (itemsAvailable == maxSize || activeReaders > 0 || activeWriters > 0) {
        qDebug("--------PAUSA DE ESCRITURA---------");
        canWrite.wait(&mutex);
    }

    // TODO: Verificar si se ha alcanzado el límite total de escrituras y actuar en consecuencia.
    if (totalWrites >= maxWrites) {
        // HINT: Debe retornar un valor especial si no se permite más escritura. Por ejemplo -1.
        return -1;
    }

    ++activeWriters;

    // TODO: Implementar la lógica para escribir en el buffer y actualiza el estado de las variables.
    int writePosition = rear;
    queue[rear] = num;
    rear = (rear + 1) % maxSize;
    ++itemsAvailable;
    ++totalWrites;
        // HINT: Deberás actualizar el estado del rear, itemsAvailable y totalWrites.
        // Además de escribir en el buffer


    --activeWriters;
    if (waitingWriters > 0) {
        canWrite.wakeOne();
    } else {
        canRead.wakeAll(); // Notifica a los lectores que hay nuevos elementos disponibles
    }
    return writePosition;
}
