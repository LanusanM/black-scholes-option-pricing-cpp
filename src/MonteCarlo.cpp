#include "MonteCarlo.h"
#include <cmath>
#include <algorithm> 

MonteCarlo::MonteCarlo(DataFile* data_file)
    : _S0(data_file->Get_S0()),
      _K(data_file->Get_K()),
      _r(data_file->Get_r()),
      _sigma(data_file->Get_sigma()),
      _tfinal(data_file->Get_tfinal()),
      _dt(data_file->Get_dt()),
      _gen(std::mt19937_64(std::random_device{}())) 
{
}





double MonteCarlo::CallPrice(int Nmc) const
{
    std::normal_distribution<double> normal(0.0, 1.0);

    int Nt = static_cast<int>(_tfinal / _dt);

    double somme_payoff = 0.0;

    double a = (_r - 0.5 * _sigma * _sigma) * _dt;
    double b = _sigma * std::sqrt(_dt);

    for (int k = 0; k < Nmc; ++k) {

        double Sn = _S0;

        for (int n = 0; n < Nt; ++n) {
            double Z = normal(_gen);   
            Sn *= std::exp(a + b * Z);
        }

        double payoff = std::max(Sn - _K, 0.0);
        somme_payoff += payoff;
    }

    double mean_payoff = somme_payoff / static_cast<double>(Nmc);

    return std::exp(-_r * _tfinal) * mean_payoff;
}



double MonteCarlo::PutPrice(int Nmc) const
{
    std::normal_distribution<double> normal(0.0, 1.0);

    int Nt = static_cast<int>(_tfinal / _dt);

    double somme_payoff = 0.0;

    double a = (_r - 0.5 * _sigma * _sigma) * _dt;
    double b = _sigma * std::sqrt(_dt);

    for (int k = 0; k < Nmc; ++k) {

        double Sn = _S0;

        for (int n = 0; n < Nt; ++n) {
            double Z = normal(_gen);
            Sn *= std::exp(a + b * Z);
        }

        double payoff = std::max(_K-Sn, 0.0);
        somme_payoff += payoff;
    }

    double mean_payoff = somme_payoff / static_cast<double>(Nmc);

    return std::exp(-_r * _tfinal) * mean_payoff;
}



double MonteCarlo::CallAtS(double S, int Nmc) const {
    std::normal_distribution<double> normal(0.0, 1.0);
    double somme = 0.0;
    for (int k = 0; k < Nmc; ++k) {
        double ST = S * std::exp((_r - 0.5*_sigma*_sigma)*_tfinal + _sigma*std::sqrt(_tfinal)*normal(_gen));
        somme += std::max(ST - _K, 0.0);
    }
    return std::exp(-_r * _tfinal) * (somme / Nmc);
}

double MonteCarlo::PutAtS(double S, int Nmc) const {
    std::normal_distribution<double> normal(0.0, 1.0);
    double somme = 0.0;
    for (int k = 0; k < Nmc; ++k) {
        double ST = S * std::exp((_r - 0.5*_sigma*_sigma)*_tfinal + _sigma*std::sqrt(_tfinal)*normal(_gen));
        somme += std::max(_K - ST, 0.0);
    }
    return std::exp(-_r * _tfinal) * (somme / Nmc);
}
