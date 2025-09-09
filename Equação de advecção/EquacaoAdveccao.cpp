#include<iostream>
#include<fstream>
#include<string>

using namespace std;

// Função para gerar o script do GNUPlot e salvar o gráfico
void plot_and_save_data(int step) {
    ofstream gnuplotScript("plot_script.gp");
    gnuplotScript << "set terminal png" << endl; // Define o formato de saída como PNG
    gnuplotScript << "set output 'grafico_t" << step << ".png'" << endl; // Define o nome do arquivo de saída
    gnuplotScript << "set title 'Advecção Pura (t = " << step * 0.05 << ")'" << endl;
    gnuplotScript << "set xlabel 'Posição (x)'" << endl;
    gnuplotScript << "set ylabel 'u(x,t)'" << endl;
    gnuplotScript << "plot 'solucao.dat' with lines title 'Solução Numérica'" << endl;
    gnuplotScript.close();

    // Executa o GNUPlot
    string command = "gnuplot plot_script.gp"; // Removido o -p para não abrir a janela
    system(command.c_str());
}

int main() {
    // Parâmetros do problema
    const double L = 1.0;
    const double u_vel = 1.0;
    
    // Parâmetros da simulação
    const int nx = 101;
    const double dx = L / (nx - 1);
    const double cfl = 0.5; // Condição CFL para estabilidade
    const double dt = cfl * dx / u_vel;
    
    // Novo: Calculamos o número de passos para atingir t=5.0
    const double t_final = 5.0;
    const int num_steps = static_cast<int>(t_final / dt);

    // Vetores para a solução
    double u_antigo[nx];
    double u_novo[nx];

    // Condição inicial (onda quadrada)
    for (int i = 0; i < nx; ++i) {
        double x = i * dx;
        if (x >= 0.4 && x <= 0.6) {
            u_antigo[i] = 1.0;
        } else {
            u_antigo[i] = 0.0;
        }
    }

    // Laço de tempo
    for (int n = 0; n <= num_steps; ++n) {
        // Salva os dados em um arquivo para o GNUPlot
        ofstream dataFile("solucao.dat");
        for (int i = 0; i < nx; ++i) {
            dataFile << i * dx << " " << u_antigo[i] << endl;
        }
        dataFile.close();

        // Salva o gráfico a cada 20 passos para não gerar muitos arquivos
        if (n % 20 == 0) {
            plot_and_save_data(n);
            cout << "Gráfico para o passo de tempo " << n << " (t = " << n * dt << ") salvo em grafico_t" << n << ".png" << endl;
        }

        // Aplica o esquema de diferenças finitas (Upwind)
        for (int i = 1; i < nx - 1; ++i) {
            u_novo[i] = u_antigo[i] - (u_vel * dt / dx) * (u_antigo[i] - u_antigo[i - 1]);
        }

        // Condição de contorno
        u_novo[0] = u_antigo[0] - (u_vel * dt / dx) * (u_antigo[0] - u_antigo[nx - 1]);

        // Atualiza o vetor de solução
        for (int i = 0; i < nx; ++i) {
            u_antigo[i] = u_novo[i];
        }
    }

    cout << "Simulação concluída. O tempo final é t = " << num_steps * dt << "." << endl;

    return 0;
}
