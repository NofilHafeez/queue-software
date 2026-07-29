#include <iostream>
#include <cmath>
using namespace std;

void calculateGGS(double lambda,
                  double mu,
                  double arrivalVariance,
                  double serviceVariance,
                  int servers)
{
    double rho = lambda / (servers * mu);

    if (rho >= 1)
    {
        cerr << "Error: System unstable";
        return;
    }

    // Mean times
    double meanArrival = 1.0 / lambda;
    double meanService = 1.0 / mu;

    // Squared coefficients of variation
    double Ca2 = arrivalVariance / (meanArrival * meanArrival);
    double Cs2 = serviceVariance / (meanService * meanService);

    // ---------- M/M/S ----------
    double a = lambda / mu;
    double sum = 0.0;

    for (int n = 0; n < servers; n++)
        sum += pow(a, n) / tgamma(n + 1);

    double last =
        pow(a, servers) /
        (tgamma(servers + 1) * (1 - rho));

    double P0 = 1.0 / (sum + last);

    double Lq_mm =
        (P0 * pow(a, servers) * rho) /
        (tgamma(servers + 1) * pow(1 - rho, 2));

    double Wq_mm = Lq_mm / lambda;

    // ---------- Allen-Cunneen Approximation ----------
    double factor = (Ca2 + Cs2) / 2.0;

    double Wq = factor * Wq_mm;
    double Lq = lambda * Wq;
    double W = Wq + (1.0 / mu);
    double L = lambda * W;
    double idle = 1 - rho;

    cout << rho << ","
         << L << ","
         << Lq << ","
         << W << ","
         << Wq << ","
         << idle << ","
         << P0;
}