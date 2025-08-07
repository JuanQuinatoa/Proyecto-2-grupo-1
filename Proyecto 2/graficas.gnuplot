set title 'Area Factible y Solucion Optima'
set xlabel 'Mesas'
set ylabel 'Sillas'
set grid
set key outside
set style fill transparent solid 0.3
set xrange [0:60]
set yrange [0:*]
$R_X2_60 << EOD
0 60
1000 60
EOD
$R0 << EOD
0 80
60 0
EOD
$R1 << EOD
0 100
50 0
EOD
$Area << EOD
0 0
50 0
30 40
15 60
0 60
0 0
EOD
$Opt << EOD
30 40
EOD
plot $R0 with lines lc 1 lw 2 title 'Restriccion 1', $R1 with lines lc 2 lw 2 title 'Restriccion 2', $R_X2_60 with lines lc rgb 'blue' lw 2 title 'Sillas <= 60', $Area with filledcurves closed lc rgb 'green' title 'Area Factible', $Opt with points pt 7 ps 2 lc rgb 'red' title 'Punto Optimo'
set label 'Z = 410.00' at 30.00,40.00 offset 1,1
set label '(30.00,40.00)' at 30.00,40.00 offset 1,-1
