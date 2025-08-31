set title "LED UI-Kennlinie" noenhanced
set key autotitle columnhead top left
set xlabel "Spannung in V"; set ylabel "Strom in mA"
set grid


plot for [i=1:words(ARG1):2] word(ARG1, i) using 1:4 with lines linecolor \
  rgb word(ARG1, i+1) title word(ARG1, i) noenhanced

pause mouse close

set term 'pngcairo' size 1024,600 # for svg: set term svg' 
set output ARG0.strftime('%F_%H-%M-%S', time(0)).'.png'
replot  
