set terminal png
set output 'grafico_t1000.png'
set title 'Advecção Pura (t = 50)'
set xlabel 'Posição (x)'
set ylabel 'u(x,t)'
plot 'solucao.dat' with lines title 'Solução Numérica'
