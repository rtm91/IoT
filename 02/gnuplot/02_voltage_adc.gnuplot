set t wxt noraise
set title "Spannung (".ARG1.")" noenhanced
set key autotitle columnhead
set xlabel "Zeit in ms"; set ylabel "Spannung in V"
set grid

end=0; bind "x" "end = 1"

while(end==0) {
	plot ARG1 using 1:2 with lines
	pause 0.2
}

set term 'pngcairo' size 1024,600 # for svg: set term 'svg' 
set output ARG1.strftime('%F_%H-%M-%S', time(0)).'.png'
replot  
