set terminal pdfcairo enhanced color font ",20" size 20cm,12cm
set output "courbes/sensibilite_sigma.pdf"

set title "Évolution de l'erreur en fonction de la Volatilité"
set xlabel "Volatilité (sigma)"
set ylabel "Erreur absolue"
set grid
set logscale y # L'erreur varie souvent sur plusieurs ordres de grandeur

plot "Data/erreur_sigma.dat" using 1:2 with linespoints lw 2 lc "red"  title "Erreur Monte Carlo", \
     "Data/erreur_sigma.dat" using 1:3 with linespoints lw 2 lc "blue" title "Erreur EDP"