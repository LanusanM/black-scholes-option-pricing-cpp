#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>

#include "DataFile.h"
#include "solution.h"
#include "MonteCarlo.h"
#include "EDP.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Usage : " << argv[0] << "Data/data.toml" << std::endl;
        return 1;
    }

    DataFile* df = new DataFile(argv[1]);

    Solution sol(df);
    MonteCarlo mc(df);
    EDP ed(df);

    double call0 = sol.CallExactAt0();
    double put0 = sol.PutExactAt0();

    int Nmc = df->Get_Nmc();

    std::cout << "Prix exact du call : " << call0 << std::endl;
    std::cout << "Prix Call Monte Carlo (" << Nmc << " simulations) : " << mc.CallPrice(Nmc) << std::endl;
    std::cout << "Prix Call par DF : " << ed.CallPrice() << std::endl;
    std::cout << std::endl;
    std::cout << "Prix exact du put : " << put0 << std::endl;
    std::cout << "Prix Put Monte Carlo (" << Nmc << " simulations) : " << mc.PutPrice(Nmc) << std::endl;
    std::cout << "Prix Put par DF  : " << ed.PutPrice() << std::endl;
    std::cout << std::endl;

    // --- VALIDATION M-C (Call et Put) ---
    std::vector<int> Ntests = {1000, 5000, 10000, 50000};
    int nb_repetition = 30;

    std::ofstream fout_call("Data/erreur_call_mc.dat");
    std::ofstream fout_put("Data/erreur_put_mc.dat");

    for (int N : Ntests) {
        double somme_erreurs_call = 0.0;
        double somme_erreurs_put = 0.0;

        for (int i = 0; i < nb_repetition; ++i) {
            somme_erreurs_call += std::abs(call0 - mc.CallPrice(N));
            somme_erreurs_put += std::abs(put0 - mc.PutPrice(N));
        }

        double erreur_moyenne_call = somme_erreurs_call / nb_repetition;
        double erreur_moyenne_put = somme_erreurs_put / nb_repetition;

        fout_call << N << " " << erreur_moyenne_call << "\n";
        fout_put << N << " " << erreur_moyenne_put << "\n";

        std::cout << "N = " << N
                  << " | Erreur Moyenne Call = " << erreur_moyenne_call
                  << " | Erreur Moyenne Put = " << erreur_moyenne_put << std::endl;
    }

    fout_call.close();
    fout_put.close();

    // --- VALIDATION EDP (Call et Put) ---
    std::cout << "\n--- Validation EDP ---" << std::endl;

    std::vector<int> Ns_tests = {50, 100, 150, 200};
    std::vector<int> Nt_tests = {4000, 16000, 36000, 64000};

    std::ofstream fout_edp_call("Data/erreur_edp_call.dat");
    std::ofstream fout_edp_put("Data/erreur_edp_put.dat");

    for (size_t i = 0; i < Ns_tests.size(); ++i) {
        int Ns = Ns_tests[i];
        int Nt = Nt_tests[i];

        ed.Set_Ns(Ns);
        ed.Set_Nt(Nt);

        std::cout << "Test EDP Ns=" << Ns << " Nt=" << Nt << "..." << std::endl;

        double call_edp_val = ed.CallPrice();
        double put_edp_val = ed.PutPrice();

        double err_call = std::abs(call0 - call_edp_val);
        double err_put = std::abs(put0 - put_edp_val);

        fout_edp_call << Ns << " " << err_call << "\n";
        fout_edp_put << Ns << " " << err_put << "\n";

        std::cout << "  -> Erreur Call: " << err_call << " | Erreur Put: " << err_put << std::endl;
    }

    fout_edp_call.close();
    fout_edp_put.close();

    // --- ÉTUDE DE SENSIBILITÉ À LA VOLATILITÉ (SIGMA) ---
    std::cout << "\n--- Étude de sensibilité à la Volatilité (sigma) ---" << std::endl;

    std::vector<double> sigmas = {0.05, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8};
    int Nmc_fixe = 100000;
    int Ns_fixe = 100;
    int Nt_fixe = 20000;
    int rep_mc = 10;

    std::ofstream fout_sigma("Data/erreur_sigma.dat");
    ed.Set_Ns(Ns_fixe);
    ed.Set_Nt(Nt_fixe);

    for (double s : sigmas) {
        sol.Set_sigma(s);
        mc.Set_sigma(s);
        ed.Set_sigma(s);

        double exact = sol.CallExactAt0();

        double somme_err_mc = 0.0;
        for (int i = 0; i < rep_mc; ++i) {
            somme_err_mc += std::abs(exact - mc.CallPrice(Nmc_fixe));
        }
        double err_mc = somme_err_mc / rep_mc;

        double err_edp = std::abs(exact - ed.CallPrice());

        fout_sigma << s << " " << err_mc << " " << err_edp << "\n";
        std::cout << "sigma = " << s << " | Err MC: " << err_mc << " | Err EDP: " << err_edp << std::endl;
    }
    fout_sigma.close();




// --- GÉNÉRATION DU GRAPHIQUE GLOBAL (CALL & PUT) ---
    std::cout << "\nGeneration du profil global S0 (EDP vs MC vs Exact)..." << std::endl;
    

    ed.Set_Ns(100); 
    ed.Set_Nt(20000); 
    
 
    std::vector<double> edp_c = ed.Call_Curve();
    std::vector<double> edp_p = ed.Put_Curve();
    
    double K = df->Get_K();
    double dS = df->Get_Smax() / 100.0;

    std::ofstream fout_g("Data/pricing_global.dat");
    for (int i = 0; i <= 100; ++i) {
        double Si = i * dS;
        
    
        if (Si >= 0.5 * K && Si <= 1.5 * K) {
            double ex_c = sol.CallExact(Si, 0.0);
            double ex_p = sol.PutExact(Si, 0.0);
            
         
            if (i % 5 == 0) { 
                double mc_c = mc.CallAtS(Si, 20000);
                double mc_p = mc.PutAtS(Si, 20000);
                
              
                fout_g << Si << " " << edp_c[i] << " " << ex_c << " " << mc_c << " " 
                       << edp_p[i] << " " << ex_p << " " << mc_p << "\n";
            } else {
                
                fout_g << Si << " " << edp_c[i] << " " << ex_c << " NaN " 
                       << edp_p[i] << " " << ex_p << " NaN\n";
            }
        }
    }
    fout_g.close();
    

    delete df;
    return 0;
}
 
