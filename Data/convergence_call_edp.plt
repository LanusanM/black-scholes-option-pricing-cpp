set terminal pdfcairo enhanced color font ",24" size 24cm,15cm
set encoding utf8

set output "courbes/courbe_convergence_EDP_call.pdf"

# --------------------- Légende ---------------------
set key top right font ",14" box width -3 height 0.8
set format x "10^{%L}"
set format y "10^{%L}"

# --------------------- Axes ------------------------
set title "Convergence EDP - Option Call"
set xlabel "Nombre de points N_s"
set ylabel "Erreur absolue"

# --------------------- Échelle log-log -------------
set logscale x
set logscale y

# ----------------- Modèle en log-log ---------------
df_call(x) = a_call*x + b_call

# ------------------- Fit ---------------------------
fit df_call(x) "Data/erreur_edp_call.dat" using (log($1)):(log($2)) via a_call, b_call

# ------------------- Fonction pour le tracé -------
f_call(x) = exp( df_call(log(x)) )

# ------------------- Plot --------------------------
plot "Data/erreur_edp_call.dat" using 1:2 w p ps 2 lw 1.5 lc "blue" title "Erreur EDP Call", \
     f_call(x) with lines lw 2 lc "blue" title sprintf("Pente Call: %.2f", a_call)