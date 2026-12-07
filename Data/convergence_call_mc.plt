set terminal pdfcairo enhanced color font ",24" size 24cm,15cm
set encoding utf8

# Le PDF sort dans le dossier "courbes"
set output "courbes/courbe_convergence_call_MC.pdf"

# --------------------- Légende ---------------------
set key bottom right font ",14" box width -3 height 0.8
set format x "10^{%L}"
set format y "10^{%L}"

# --------------------- Axes ------------------------
set title "Convergence Monte Carlo (erreur sur le call)"
set xlabel "Nombre de simulations Nmc"
set ylabel "Erreur moyenne"

# --------------------- Échelle log-log -------------
set logscale x
set logscale y

# ----------------- Modèle en log-log ---------------
# On ajuste log(erreur) = a_MC * log(N) + b_MC
df_MC(x) = a_MC*x + b_MC

# ------------------- Fit ---------------------------
fit df_MC(x) "Data/erreur_call_mc.dat" using (log($1)):(log($2)) via a_MC, b_MC

# ------------------- Fonction "normale" ------------
# f_MC(N) = exp( a_MC * log(N) + b_MC ) = N^{a_MC} * exp(b_MC)
f_MC(x) = exp( df_MC(log(x)) )

# ------------------- Plot --------------------------
plot \
  "Data/erreur_call_mc.dat" using 1:2 w p ps 2 lw 1.5 lc "red"  title "Erreur Monte Carlo", \
  f_MC(x)         w l    lw 2.0       lc "red" title sprintf("pente ≈ %.2f", a_MC)
