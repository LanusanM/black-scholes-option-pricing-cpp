#ifndef _DATA_FILE_H

#include <string>
#include <vector>
#include <iostream>


class DataFile {
private:
   // Tous les paramètres contenus dans le fichier de données
   double _S0;
   double _K;
   double _r;
   double _sigma;
   double _tfinal;
   double _dt;
   int _Ns;
   int _Nt;
   double _Smax;
   int _Nmc;
   


   std::string _results;
   const std::string _file_name;
   



public:
  
   DataFile(std::string file_name);

   const double & Get_S0() const {return _S0;};
   const double & Get_K() const {return _K;};
   const double & Get_r() const {return _r;};
   const double & Get_sigma() const {return _sigma;};
   const double & Get_tfinal() const {return _tfinal;};
   const double & Get_dt() const {return _dt;};
   const int & Get_Ns() const {return _Ns;};
   const int & Get_Nt() const {return _Nt;};
   const double & Get_Smax() const {return _Smax;};
   const int & Get_Nmc() const {return _Nmc;};

     
   const std::string & Get_results() const {return _results;};

};

#define _DATA_FILE_H
#endif

