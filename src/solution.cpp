#include "solution.h"
#include <cmath>
#include <algorithm> 

Solution::Solution(DataFile* data_file)
    : _S0(data_file->Get_S0()),
      _K(data_file->Get_K()),
      _r(data_file->Get_r()),
      _sigma(data_file->Get_sigma()),
      _tfinal(data_file->Get_tfinal())
{
}

double Solution::fdr_normale(double x) const {

    return 0.5 * (1.0 + std::erf(x / std::sqrt(2.0)));
}

double Solution::CallExact(double S, double t) const {

    double tau = _tfinal - t;


    if (tau <= 0.0) {
        return std::max(S - _K, 0.0);
    }

    double sqrt_tau = std::sqrt(tau);

    double d1 = (std::log(S / _K) + (_r + 0.5 * _sigma * _sigma) * tau)
                / (_sigma * sqrt_tau);
    double d2 = d1 - _sigma * sqrt_tau;

    return S * fdr_normale(d1)- _K * std::exp(-_r * tau) * fdr_normale(d2);
}

double Solution::CallExactAt0() const {
    return CallExact(_S0, 0.0);
}


double Solution::PutExact(double S, double t) const {

    double tau = _tfinal - t;


    if (tau <= 0.0) {
        return std::max(_K-S, 0.0);
    }

    double sqrt_tau = std::sqrt(tau);

    double d1 = (std::log(S / _K) + (_r + 0.5 * _sigma * _sigma) * tau)
                / (_sigma * sqrt_tau);
    double d2 = d1 - _sigma * sqrt_tau;

    return -S * fdr_normale(-d1) + _K * std::exp(-_r * tau) * fdr_normale(-d2);
}


double Solution::PutExactAt0() const {
    return PutExact(_S0, 0.0);
}
