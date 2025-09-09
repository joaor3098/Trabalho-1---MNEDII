#include<iostream>
#include<fstream>
#include<string>

using namespace std;

// Função para gerar o script do GNUPlot e salvar o gráfico
void plot_and_save_data(int step) {
    ofstream gnuplotScript("plot_script.gp");
    gnuplotScript << "set terminal png" << endl;
    gnuplotScript << "set output 'difusao_t" << step << ".png'" << endl;
    gnuplotScript << "set title 'Difusão Pura (t = " << step * 0.05 << ")'" << endl;
    gnuplotScript << "set xlabel 'Posição (x)'" << endl;
    gnuplotScript << "set ylabel 'u(x,t)'" << endl;
    gnuplotScript << "plot 'solucao.dat' with lines title 'Solução Numérica'" << endl;
    gnuplotScript.close();

    // Executa o GNUPlot
    string command = "gnuplot plot_script.gp";
    system(command.c_str());
}

int main() {
    // Parâmetros do problema
    const double L = 1.0;
    const double D = 0.1; // Coeficiente de difusão (D > 0)
    
    // Parâmetros da simulação
    const int nx = 101;
    const double dx = L / (nx - 1);
    const double r_max = 0.5; // Valor máximo para r para estabilidade
    const double dt = r_max * dx * dx / D; // Calcula dt a partir de r_max
    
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

        // Salva o gráfico a cada 50 passos para não gerar muitos arquivos
        if (n % 50 == 0) {
            plot_and_save_data(n);
            cout << "Gráfico para o passo de tempo " << n << " (t = " << n * dt << ") salvo em difusao_t" << n << ".png" << endl;
        }

        // Aplica o esquema de diferenças finitas (FTCS) para difusão
        for (int i = 1; i < nx - 1; ++i) {
            u_novo[i] = u_antigo[i] + (D * dt / (dx * dx)) * (u_antigo[i+1] - 2 * u_antigo[i] + u_antigo[i-1]);
        }
        
        // Condições de contorno de Neumann (fluxo zero)
        u_novo[0] = u_novo[1];
        u_novo[nx-1] = u_novo[nx-2];

        // Atualiza o vetor de solução
        for (int i = 0; i < nx; ++i) {
            u_antigo[i] = u_novo[i];
        }
    }

    cout << "Simulação concluída. O tempo final é t = " << num_steps * dt << "." << endl;

    return 0;
}
