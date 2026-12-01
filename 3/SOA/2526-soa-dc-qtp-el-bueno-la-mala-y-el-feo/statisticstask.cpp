#include "statisticstask.h"
#include "functions.h"

void StatisticsTask::run()
{
    // These functions will be called with size one vectors, so we have to adapt how we call them.
    // We can call them like this: [0,1), so it calculates the statistics for the 0 position.
    mode(index, index + 1, vector);
    stddev(index, index + 1, vector);
    summation(index, index + 1, vector);
    // Add more functions to increase the workload of the program and make it more interesting to test the threads work.
    median(index, index + 1, vector);
    ordenation(index, index + 1, vector);
    shannonEntropy(index, index + 1, vector);
    trigLoad(index, index + 1, vector);
    interquartileRange(index, index + 1, vector);
    minkowskiNorm(index, index + 1, vector);
    intensiveWork(index, index + 1, vector);
    medianAbsoluteDeviation(index, index + 1, vector);
    newtonSqrtLoad(index, index + 1, vector);
    hashIntensive(index, index + 1, vector);
    pseudoFourier(index, index + 1, vector);
    lanczosGamma(index, index + 1, vector);
    extremeStressor(index, index + 1, vector);
    numericalIntegrationStress(index, index + 1, vector);
    matrixMicroStress(index, index + 1, vector);
    integerFactorizationStress(index, index + 1, vector);
    juliaSetStress(index, index + 1, vector);
}
