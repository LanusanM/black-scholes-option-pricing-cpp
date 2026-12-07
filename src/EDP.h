#ifndef _EDP_H
#define _EDP_H
#include <vector>
#include "DataFile.h"


class DataFile;

class EDP
{
public:

    void Set_Ns(int Ns) { _Ns = Ns; }
    void Set_Nt(int Nt) { _Nt = Nt; }
    explicit EDP(DataFile* data_file);


    double CallPrice() const;
    double PutPrice() const;


    void Set_sigma(double s) { _sigma = s; }



    std::vector<double> Call_Curve() const;
    std::vector<double> Put_Curve() const;






private:
    double _S0;     
    double _K;     
    double _r;       
    double _sigma;  
    double _T;       
    double _Smax;   
    int    _Ns;      
    int    _Nt;    
};

#endif
