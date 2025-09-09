set terminal png
set output 'adv_dif_t10000.png'
set title 'Advecção-Difusão (t = 5)'
set xlabel 'Posição (x)'
set ylabel 'u(x,t)'
plot 'solucao.dat' with lines title 'Solução Numérica'
