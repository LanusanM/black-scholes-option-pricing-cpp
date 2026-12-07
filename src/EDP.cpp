#include "EDP.h"
#include "DataFile.h"     
#include <vector>
#include <algorithm>       
#include <cmath>          
EDP::EDP(DataFile* data_file)
    : _S0   (data_file->Get_S0()),
      _K    (data_file->Get_K()),
      _r    (data_file->Get_r()),
      _sigma(data_file->Get_sigma()),
      _T    (data_file->Get_tfinal()),   
      _Smax (data_file->Get_Smax()),
      _Ns   (data_file->Get_Ns()),
      _Nt   (data_file->Get_Nt())
{
}


double EDP::CallPrice() const
{
  
    double dS = _Smax / static_cast<double>(_Ns);
    double dt = _T    / static_cast<double>(_Nt);

   
    std::vector<double> S(_Ns + 1);
    for (int i = 0; i <= _Ns; ++i) {
        S[i] = i * dS;
    }

    std::vector<double> V_np1(_Ns + 1);
    std::vector<double> V_n  (_Ns + 1);


    for (int i = 0; i <= _Ns; ++i) {
        V_np1[i] = std::max(S[i] - _K, 0.0);
    }


    for (int n = _Nt - 1; n >= 0; --n) {

        double t = n * dt;


        V_n[0]    = 0.0;  
        V_n[_Ns]  = _Smax - _K * std::exp(-_r * (_T - t));
       

  
        for (int i = 1; i < _Ns; ++i) {

            double Si = S[i];

            double d2VdS2 = (V_np1[i + 1] - 2.0 * V_np1[i] + V_np1[i - 1]) / (dS * dS);
            double dVdS   = (V_np1[i + 1] - V_np1[i - 1]) / (2.0 * dS);

            double term = 0.5 * _sigma * _sigma * Si * Si * d2VdS2
                          + _r * Si * dVdS
                          - _r * V_np1[i];

            V_n[i] = V_np1[i] + dt * term;
        }

        V_np1 = V_n;
    }

 

    int i0 = static_cast<int>(_S0 / dS);
    if (i0 < 0)       i0 = 0;
    if (i0 >= _Ns)    i0 = _Ns - 1;

    double S_left  = S[i0];
    double S_right = S[i0 + 1];
    double V_left  = V_np1[i0];
    double V_right = V_np1[i0 + 1];

    double price;
    if (S_right > S_left) {
        double w = (_S0 - S_left) / (S_right - S_left);
        price = (1.0 - w) * V_left + w * V_right;
    } else {
        price = V_np1[i0];
    }

    return price;
}



double EDP::PutPrice() const
{
  
    double dS = _Smax / static_cast<double>(_Ns);
    double dt = _T    / static_cast<double>(_Nt);

   
    std::vector<double> S(_Ns + 1);
    for (int i = 0; i <= _Ns; ++i) {
        S[i] = i * dS;
    }

    std::vector<double> V_np1(_Ns + 1);
    std::vector<double> V_n  (_Ns + 1);


    for (int i = 0; i <= _Ns; ++i) {
        V_np1[i] = std::max(_K-S[i], 0.0);
    }


    for (int n = _Nt - 1; n >= 0; --n) {

        double t = n * dt;


        V_n[0] = _K * std::exp(-_r * (_T - t));   // PUT
        V_n[_Ns]  = 0.0;
       

  
        for (int i = 1; i < _Ns; ++i) {

            double Si = S[i];

            double d2VdS2 = (V_np1[i + 1] - 2.0 * V_np1[i] + V_np1[i - 1]) / (dS * dS);
            double dVdS   = (V_np1[i + 1] - V_np1[i - 1]) / (2.0 * dS);

            double term = 0.5 * _sigma * _sigma * Si * Si * d2VdS2
                          + _r * Si * dVdS
                          - _r * V_np1[i];

            V_n[i] = V_np1[i] + dt * term;
        }

        V_np1 = V_n;
    }

 

    int i0 = static_cast<int>(_S0 / dS);
    if (i0 < 0)       i0 = 0;
    if (i0 >= _Ns)    i0 = _Ns - 1;

    double S_left  = S[i0];
    double S_right = S[i0 + 1];
    double V_left  = V_np1[i0];
    double V_right = V_np1[i0 + 1];

    double price;
    if (S_right > S_left) {
        double w = (_S0 - S_left) / (S_right - S_left);
        price = (1.0 - w) * V_left + w * V_right;
    } else {
        price = V_np1[i0];
    }

    return price;
}




std::vector<double> EDP::Call_Curve() const {
    double dS = _Smax / static_cast<double>(_Ns), dt = _T / static_cast<double>(_Nt);
    std::vector<double> S(_Ns + 1), V_np1(_Ns + 1), V_n(_Ns + 1);
    for (int i = 0; i <= _Ns; ++i) { S[i] = i * dS; V_np1[i] = std::max(S[i] - _K, 0.0); }
    for (int n = _Nt - 1; n >= 0; --n) {
        V_n[0] = 0.0; V_n[_Ns] = _Smax - _K * std::exp(-_r * (_T - n * dt));
        for (int i = 1; i < _Ns; ++i) {
            double d2V = (V_np1[i+1] - 2.*V_np1[i] + V_np1[i-1])/(dS*dS);
            double dV = (V_np1[i+1] - V_np1[i-1])/(2.*dS);
            V_n[i] = V_np1[i] + dt * (0.5*_sigma*_sigma*S[i]*S[i]*d2V + _r*S[i]*dV - _r*V_np1[i]);
        }
        V_np1 = V_n;
    }
    return V_np1; 
}

std::vector<double> EDP::Put_Curve() const {
    double dS = _Smax / static_cast<double>(_Ns), dt = _T / static_cast<double>(_Nt);
    std::vector<double> S(_Ns + 1), V_np1(_Ns + 1), V_n(_Ns + 1);
    for (int i = 0; i <= _Ns; ++i) { S[i] = i * dS; V_np1[i] = std::max(_K - S[i], 0.0); }
    for (int n = _Nt - 1; n >= 0; --n) {
        V_n[0] = _K * std::exp(-_r * (_T - n * dt)); V_n[_Ns] = 0.0;
        for (int i = 1; i < _Ns; ++i) {
            double d2V = (V_np1[i+1] - 2.*V_np1[i] + V_np1[i-1])/(dS*dS);
            double dV = (V_np1[i+1] - V_np1[i-1])/(2.*dS);
            V_n[i] = V_np1[i] + dt * (0.5*_sigma*_sigma*S[i]*S[i]*d2V + _r*S[i]*dV - _r*V_np1[i]);
        }
        V_np1 = V_n;
    }
    return V_np1; 
}




