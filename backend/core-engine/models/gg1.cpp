#include <iostream>
#include <cmath>
using namespace std;

void calculateGG1(double lambda,
                  double mu,
                  double arrivalVariance,
                  double serviceVariance)
{
    double rho = lambda / mu;

    if (rho >= 1)
    {
        cerr << "Error: System unstable";
        return;
    } 

    // Mean inter-arrival/service time
    double meanArrival = 1.0 / lambda;
    double meanService = 1.0 / mu;

    // Squared coefficients of variation
    double Ca2 = arrivalVariance / (meanArrival * meanArrival);
    double Cs2 = serviceVariance / (meanService * meanService);

    // Kingman's approximation
    double Wq = (rho / (1 - rho))
              * ((Ca2 + Cs2) / 2.0)
              * (1.0 / mu);

    double Lq = lambda * Wq;
    double W = Wq + (1.0 / mu);
    double L = lambda * W;
    double P0 = 1 - rho;

    cout << rho << ","
         << L << ","
         << Lq << ","
         << W << ","
         << Wq << ","
         << P0;
}