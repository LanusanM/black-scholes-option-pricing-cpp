#ifndef _SOLUTION_H
#define _SOLUTION_H

#include "DataFile.h"

class Solution {
public:

    explicit Solution(DataFile* data_file);

    // Fonction de répartition de la loi normale N(0,1)
    double fdr_normale(double x) const;

    // Prix exact d'un call européen (formule de Black-Scholes)
    double CallExact(double S, double t) const;

    // Prix exact du call au temps t = 0 (avec S = S0)
    double CallExactAt0() const;


    double PutExact(double S, double t) const;

    double PutExactAt0() const;

    void Set_sigma(double s) { _sigma = s; }

private:
    const double _S0;      // Prix initial du sous-jacent
    const double _K;       // Strike
    const double _r;       // Taux sans risque
    double _sigma;   // Volatilité
    const double _tfinal;  // Maturité T
};

#endif 


