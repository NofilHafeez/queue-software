#include <iostream>
#include <string>
#include <iomanip>

#include "models/mm1.cpp"
#include "models/mms.cpp"
#include "models/mg1.cpp"
#include "models/mgs.cpp"
#include "models/gg1.cpp"
#include "models/ggs.cpp"

using namespace std;

int main(int argc, char* argv[])
{
    if (argc < 4)
    {
        cerr << "Not enough arguments.\n";
        return 1;
    }

    string model = argv[1];
    double lambda = stod(argv[2]);
    double mu = stod(argv[3]);

    cout << fixed << setprecision(4);

    if (model == "mm1")
    {
        calculateMM1(lambda, mu);
    }
    else if (model == "mms")
    {
        if (argc < 5)
        {
            cerr << "Usage: mms lambda mu servers\n";
            return 1;
        }

        int servers = stoi(argv[4]);
        calculateMMS(lambda, mu, servers);
    }
    else if (model == "mg1")
    {
        if (argc < 5)
        {
            cerr << "Usage: mg1 lambda mu serviceVariance\n";
            return 1;
        }

        double serviceVariance = stod(argv[4]);
        calculateMG1(lambda, mu, serviceVariance);
    }
    else if (model == "mgs")
    {
        if (argc < 6)
        {
            cerr << "Usage: mgs lambda mu serviceVariance servers\n";
            return 1;
        }

        double serviceVariance = stod(argv[4]);
        int servers = stoi(argv[5]);

        calculateMGS(lambda, mu, serviceVariance, servers);
    }
    else if (model == "gg1")
    {
        if (argc < 6)
        {
            cerr << "Usage: gg1 lambda mu arrivalVariance serviceVariance\n";
            return 1;
        }

        double arrivalVariance = stod(argv[4]);
        double serviceVariance = stod(argv[5]);

        calculateGG1(lambda, mu, arrivalVariance, serviceVariance);
    }
    else if (model == "ggs")
    {
        if (argc < 7)
        {
            cerr << "Usage: ggs lambda mu arrivalVariance serviceVariance servers\n";
            return 1;
        }

        double arrivalVariance = stod(argv[4]);
        double serviceVariance = stod(argv[5]);
        int servers = stoi(argv[6]);

        calculateGGS(lambda, mu, arrivalVariance, serviceVariance, servers);
    }
    else
    {
        cerr << "Unknown model: " << model << '\n';
        return 1;
    }

    return 0;
}