#include <thread>
#include <vector>
#include "functions.h"

void dNCSolution(const int begin, const int end, const int n, std::vector<int>& vec) {
    if (n == 0) { // if there are no more divisions left, perform the calculations
        mode(begin, end, vec);
        stddev(begin, end, vec);
        summation(begin, end, vec);
        median(begin, end, vec);
        ordenation(begin, end, vec);
        shannonEntropy(begin, end, vec);
        trigLoad(begin, end, vec);
        interquartileRange(begin, end, vec);
        minkowskiNorm(begin, end, vec);
        intensiveWork(begin, end, vec);
        medianAbsoluteDeviation(begin, end, vec);
        newtonSqrtLoad(begin, end, vec);
        hashIntensive(begin, end, vec);
        pseudoFourier(begin, end, vec);
        lanczosGamma(begin, end, vec);
        extremeStressor(begin, end, vec);
        numericalIntegrationStress(begin, end, vec);
        matrixMicroStress(begin, end, vec);
        integerFactorizationStress(begin, end, vec);
        juliaSetStress(begin, end, vec);

    } else {
        int mid = (begin + end) / 2; // divide the vector in 2

        std::thread t1(dNCSolution, begin, mid, n - 1, std::ref(vec)); // create a thread for each half of the vector
        std::thread t2(dNCSolution, mid, end, n - 1, std::ref(vec)); // using std::ref to pass the vector by reference

        t1.join();
        t2.join();
    }
}