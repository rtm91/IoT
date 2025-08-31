set t wxt noraise
end=0; bind "x" "end = 1"

while(end==0) {
	plot ARG1 using 1:2 with lines
	pause 0.2
}
