#ifndef _DATA_FILE_CPP

#include "DataFile.h"
#include <fstream>
#include <iostream>
#include <cmath>
#include <toml/toml.hpp>


DataFile::DataFile(std::string file_name)
{
   // Lecture du fichier de données
   auto config = toml::parse(file_name);


   const auto& all = toml::find(config, "all");
   this->_S0 = toml::find<double>(all, "S0");
   this->_K = toml::find<double>(all, "K");
   this->_r = toml::find<double>(all, "r");
   this->_sigma = toml::find<double>(all, "sigma");
   this->_tfinal = toml::find<double>(all, "tfinal");
   this->_dt = toml::find<double>(all, "dt");
   this->_Ns = toml::find<int>(all, "Ns");
   this->_Nt = toml::find<int>(all, "Nt");
   this->_Smax = toml::find<double>(all, "Smax");
   this->_Nmc = toml::find<int>(all, "Nmc");

}

#define _DATA_FILE_CPP
#endif
