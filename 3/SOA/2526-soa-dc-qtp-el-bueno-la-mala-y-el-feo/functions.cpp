#include <vector>
#include <map>
#include <cmath>
#include <QDebug>
#include "functions.h"

/**
 * Function to calculate the mode, substracting the index of each element
 */
void mode(const int begin, const int end, std::vector<int>& vec) {
    std::map<int, int> freq; // map to store the frequency of each value
    for (int i = begin; i < end; i++) {
        int val = vec[i] - i;
        freq[val]++;
    }
    int mode = 0, maxFreq = 0;
    for (auto dat : freq) { // finding the mode by getting the maximum frequency
        if (dat.second > maxFreq) {
            maxFreq = dat.second;
            mode = dat.first;
        }
    }
    qDebug() << "Mode from index " << begin << " to " << end << " is " << mode;
}

/**
 * Function to calculate the standard deviation, adding the index of each element and dividing by 2
 */
void stddev(const int begin, const int end, std::vector<int>& vec) {
    double sum = 0;
    double count = end - begin;
    for (int i = begin; i < end; i++) { // calculating the mean
        double val = (vec[i] + i) / 2.0;
        sum += val;
    }
    double mean =  sum / count;
    double variance = 0;
    for (int i = begin; i < end; i++) { // formula for variance, using the mean calculated before
        variance += pow(((vec[i] + i) / 2.0) - mean, 2);
    }
    variance /= count;
    qDebug() << "stddev from index " << begin << " to " << end << " is " << sqrt(variance);
}

/**
 * Function to calculate the summation, multiplying the index of each element by its value
 */
void summation(const int begin, const int end, std::vector<int>& vec) {
    long long result = 0;
    for (int i = begin; i < end; i++) {
        vec[i] = vec[i] * i;
        result += vec[i]; // multiplying the index of each element by its value and adding it to the result
    }
    qDebug() << "summation from index " << begin << " to " << end << " is " << result;
}
// Add functions as posible to increase the workload of the program and make it more interesting to test the threads work.
void median(const int begin, const int end, std::vector<int>& vec) {
    if (begin >= end) return;
    std::vector<int> subVec;
    for (int i = begin; i < end; ++i) subVec.push_back(vec[i]);

    std::sort(subVec.begin(), subVec.end()); 

    double med;
    int size = subVec.size();
    if (size % 2 == 0)
        med = (subVec[size / 2 - 1] + subVec[size / 2]) / 2.0;
    else
        med = subVec[size / 2];

    qDebug() << "Median from" << begin << "to" << end << ":" << med;
}
void ordenation(const int begin, const int end, std::vector<int>& vec) {
    std::sort(vec.begin() + begin, vec.begin() + end);
    qDebug() << "Ordenation from index " << begin << " to " << end << " completed.";
}
void shannonEntropy(const int begin, const int end, std::vector<int>& vec) {
    int n = end - begin;
    if (n <= 0) return;
    std::map<int, int> counts;
    for (int i = begin; i < end; i++) counts[vec[i]]++;

    double entropy = 0;
    for (auto const& [val, freq] : counts) {
        double p = static_cast<double>(freq) / n;
        entropy -= p * std::log2(p);
    }
}
void trigLoad(const int begin, const int end, std::vector<int>& vec) {
    double sum = 0;
    for (int i = begin; i < end; i++) {
        sum += std::sin(static_cast<double>(vec[i])) * std::cos(static_cast<double>(i));
    }
}
void interquartileRange(const int begin, const int end, std::vector<int>& vec) {
    int n = end - begin;
    if (n < 4) return;
    std::vector<int> subVec(vec.begin() + begin, vec.begin() + end);
    std::sort(subVec.begin(), subVec.end());
    
    int q1 = subVec[n / 4];
    int q3 = subVec[3 * n / 4];
    int iqr = q3 - q1;
}
void minkowskiNorm(const int begin, const int end, std::vector<int>& vec) {
    double sum = 0;
    for (int i = begin; i < end; i++) {
        sum += std::pow(std::abs(static_cast<double>(vec[i])), 3.0);
    }
    double norm = std::pow(sum, 1.0/3.0);
}
void intensiveWork(const int begin, const int end, std::vector<int>& vec) {
    double result = 0;
    for (int i = begin; i < end; i++) {
        double val = static_cast<double>(vec[i]);
        for (int j = 0; j < 100; j++) {
            val = std::sqrt(std::abs(val + j));
        }
        result += val;
    }
}
void medianAbsoluteDeviation(const int begin, const int end, std::vector<int>& vec) {
    int n = end - begin;
    if (n < 2) return;

    std::vector<int> subVec(vec.begin() + begin, vec.begin() + end);
    std::sort(subVec.begin(), subVec.end());
    double median = subVec[n / 2];

    std::vector<double> deviations;
    for (int i = 0; i < n; i++) {
        deviations.push_back(std::abs(subVec[i] - median));
    }
    std::sort(deviations.begin(), deviations.end());
    double mad = deviations[n / 2];
}
void newtonSqrtLoad(const int begin, const int end, std::vector<int>& vec) {
    for (int i = begin; i < end; i++) {
        double x = std::abs(static_cast<double>(vec[i]));
        double root = x / 2.0;
        if (x > 0) {
            for (int j = 0; j < 100; j++) {
                root = 0.5 * (root + (x / root));
            }
        }
    }
}
void hashIntensive(const int begin, const int end, std::vector<int>& vec) {
    for (int i = begin; i < end; i++) {
        unsigned int hash = 0x811c9dc5;
        unsigned int value = static_cast<unsigned int>(vec[i]);
        for (int j = 0; j < 50; j++) { 
            hash ^= (value + j);
            hash *= 0x01000193;
        }
    }
}
void pseudoFourier(const int begin, const int end, std::vector<int>& vec) {
    double real = 0, imag = 0;
    int n = end - begin;
    for (int i = begin; i < end; i++) {
        double angle = 2.0 * M_PI * i / n;
        for (int k = 0; k < 10; k++) { 
            real += vec[i] * std::cos(k * angle);
            imag -= vec[i] * std::sin(k * angle);
        }
    }
}
void lanczosGamma(const int begin, const int end, std::vector<int>& vec) {
    double p[] = {676.5203681218851, -1259.1392167224028, 771.32342877765313, -176.61502916214059, 12.507343278686905, -0.13857109526572012};
    
    for (int i = begin; i < end; i++) {
        double x = std::abs(static_cast<double>(vec[i] % 10)) + 1.0;
        double g = 7.0;
        double a = p[0];
        double t = x + g + 0.5;
        for (int j = 1; j < 6; j++) {
            a += p[j] / (x + j);
        }
        double res = std::sqrt(2.0 * M_PI) * std::pow(t, x + 0.5) * std::exp(-t) * a;
    }
}
bool isPrime(int n) {
    if (n <= 1) return false;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}
void extremeStressor(const int begin, const int end, std::vector<int>& vec) {
    for (int i = begin; i < end; i++) {
        double baseValue = std::abs(static_cast<double>(vec[i]));
        long primeCount = 0;
        for (int j = 0; j < 5000; j++) {
            if (isPrime(j)) primeCount++;
        }
        double myPi = 0.0;
        for (int j = 0; j < 100000; j++) {
            double term = (j % 2 == 0 ? 1.0 : -1.0) / (2.0 * j + 1.0);
            myPi += term;
        }
        myPi *= 4.0;
        double crunch = baseValue;
        for (int j = 0; j < 500; j++) {
            crunch = std::sin(crunch) * std::cos(crunch) + std::tan(0.1);
            crunch = std::sqrt(std::abs(crunch)) + std::exp(std::log1p(0.001));
        }
        if (myPi < 0) vec[i] = 0; 
    }
}
void planckLawStress(const int begin, const int end, std::vector<int>& vec) {
    const double h = 6.626e-34;
    const double c = 3.0e8;
    const double k = 1.38e-23; 
    
    for (int i = begin; i < end; i++) {
        double temp = std::abs(vec[i]) + 300.0; 
        double energySum = 0;
        for (int lambda = 400; lambda < 800; lambda++) {
            double l = lambda * 1e-9;
            double exponent = (h * c) / (l * k * temp);
            energySum += (2.0 * h * c * c) / (std::pow(l, 5) * (std::exp(exponent) - 1.0));
        }
    }
}
void juliaSetStress(const int begin, const int end, std::vector<int>& vec) {
    for (int i = begin; i < end; i++) {
        double zx = 1.5 * (i % 100 - 50) / 50.0;
        double zy = (vec[i] % 100 - 50) / 50.0;
        double cx = -0.7, cy = 0.27015;
        int iter = 0;
        while (zx * zx + zy * zy < 4 && iter < 1000) {
            double temp = zx * zx - zy * zy + cx;
            zy = 2.0 * zx * zy + cy;
            zx = temp;
            iter++;
        }
    }
}
void integerFactorizationStress(const int begin, const int end, std::vector<int>& vec) {
    for (int i = begin; i < end; i++) {
        long target = std::abs(vec[i]) * 1000000L + 7; 
        long largestFactor = 1;
        for (long d = 2; d * d <= target; d++) {
            while (target % d == 0) {
                largestFactor = d;
                target /= d;
            }
        }
    }
}
void numericalIntegrationStress(const int begin, const int end, std::vector<int>& vec) {
    for (int i = begin; i < end; i++) {
        double a = 0, b = std::abs(vec[i] % 10) + 1.0;
        int n = 5000;
        double h = (b - a) / n;
        double sum = 0;
        for (int j = 0; j <= n; j++) {
            double x = a + j * h;
            double fx = std::exp(-x * x) * std::cos(x);
            double weight = (j == 0 || j == n) ? 1 : (j % 2 == 0 ? 2 : 4);
            sum += weight * fx;
        }
        double result = (h / 3.0) * sum;
    }
}
void matrixMicroStress(const int begin, const int end, std::vector<int>& vec) {
    for (int i = begin; i < end; i++) {
        double A[5][5], B[5][5], C[5][5] = {0};
        for(int r=0; r<5; r++) {
            for(int c=0; c<5; c++) {
                A[r][c] = vec[i] * 0.01;
                B[r][c] = i * 0.02;
            }
        }
        for(int loop=0; loop<100; loop++) {
            for(int r=0; r<5; r++)
                for(int c=0; c<5; c++)
                    for(int k=0; k<5; k++)
                        C[r][c] += A[r][k] * B[k][c];
        }
    }
}