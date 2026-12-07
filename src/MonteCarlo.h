#ifndef MONTECARLO_H
#define MONTECARLO_H

#include "DataFile.h"
#include <random>

class MonteCarlo {
public:

    explicit MonteCarlo(DataFile* data_file);


    double CallPrice(int Nmc) const;
    double PutPrice(int Nmc) const;

    void Set_sigma(double s) { _sigma = s; }

    double CallAtS(double S, int Nmc) const;
    double PutAtS(double S, int Nmc) const;
private:
    const double _S0;     
    const double _K;       
    const double _r;      
    double _sigma;  
    const double _tfinal; 
    const double _dt;


    mutable std::mt19937_64 _gen;
};

#endif 
