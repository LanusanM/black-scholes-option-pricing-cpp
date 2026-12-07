set terminal pdfcairo enhanced color font ",18" size 24cm,15cm
set output "courbes/profil_pricing_global.pdf"
set title "Comparaison Multi-Modèles : Call et Put"
set xlabel "Prix du sous-jacent (S_0)"
set ylabel "Prix de l'option (V)"
set grid
set key left top
set datafile missing "-1.0"

plot "Data/pricing_global.dat" u 1:3 w l lw 6 lc rgb "cyan" t "Exact Call", \
     "Data/pricing_global.dat" u 1:2 w l lw 2 lc "blue"       t "EDP Call", \
     "Data/pricing_global.dat" u 1:4 w p pt 7 ps 1.2 lc "navy"   t "MC Call", \
     "Data/pricing_global.dat" u 1:6 w l lw 6 lc rgb "orange" t "Exact Put", \
     "Data/pricing_global.dat" u 1:5 w l lw 2 lc "red"        t "EDP Put", \
     "Data/pricing_global.dat" u 1:7 w p pt 7 ps 1.2 lc "dark-red" t "MC Put"