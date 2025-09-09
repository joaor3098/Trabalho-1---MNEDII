set terminal png
set output 'difusao_t10000.png'
set title 'Difusão Pura (t = 500)'
set xlabel 'Posição (x)'
set ylabel 'u(x,t)'
plot 'solucao.dat' with lines title 'Solução Numérica'
