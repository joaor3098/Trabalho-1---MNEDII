#include<iostream>
#include<fstream>
#include<string>
#include<vector> // Incluído para usar std::vector, que é mais seguro e flexível
#include<algorithm> // Necessário para a função std::min
#include <cstdlib>
#include <iomanip> // Para formatar a saída com setprecision

using namespace std;

// Função para gerar o script do GNUPlot e salvar o gráfico
void plot_and_save_data(int step, double dt) {
    ofstream gnuplotScript("plot_script.gp");
    gnuplotScript << "set terminal png" << endl;
    gnuplotScript << "set output 'adv_dif_t" << step << ".png'" << endl;
    gnuplotScript << "set title 'Advecção-Difusão (t = " << step * dt << ")'" << endl;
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
    const double c = 1;    // Velocidade de advecção
    const double D = 0.01;   // Coeficiente de difusão
    
    // Parâmetros da simulação
    const int nx = 101;
    const double dx = L / (nx - 1);
    
    // Condições para estabilidade
    // CFL (Advecção): c * dt / dx <= 1
    // Difusão: D * dt / dx^2 <= 0.5
    // Calculamos o dt para satisfazer ambas as condições simultaneamente
    const double dt_adv = dx / c;
    const double dt_dif = 0.5 * (dx * dx / D);
    const double dt = min(dt_adv, dt_dif); // O menor dt garante a estabilidade

    const double t_final = 5.0;
    const int num_steps = static_cast<int>(t_final / dt);

    // Vetores para a solução
    vector<double> u_antigo(nx);
    vector<double> u_novo(nx);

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

        // Salva o gráfico a cada 50 passos
        if (n % 50 == 0) {
            plot_and_save_data(n, dt);
            cout << "Gráfico para o passo de tempo " << n << " (t = " << n * dt << ") salvo em adv_dif_t" << n << ".png" << endl;
            
            // Imprime os valores principais no terminal
            cout << "\n--- Valores para o passo de tempo " << n << " ---\n";
            cout << fixed << setprecision(4);
            for (int i = 1; i < nx; ++i) {
                if (i % 10 == 0) { // Verifica se a posição é um múltiplo de 0.1
                    cout << "Posição (x) = " << i * dx << ": " << "Valor = " << u_antigo[i] << endl;
                }
            }
        }

        // Aplica o esquema Upwind-FTCS para advecção-difusão
        for (int i = 1; i < nx - 1; ++i) {
            // Termo de Advecção (Upwind) + Termo de Difusão (FTCS)
            u_novo[i] = u_antigo[i] - (c * dt / dx) * (u_antigo[i] - u_antigo[i-1])
                                     + (D * dt / (dx * dx)) * (u_antigo[i+1] - 2 * u_antigo[i] + u_antigo[i-1]);
        }
        
        // Condições de contorno cíclica para ambos os termos
        // O valor do ponto 0 depende do ponto nx-1
        u_novo[0] = u_antigo[0] - (c * dt / dx) * (u_antigo[0] - u_antigo[nx - 1])
                                 + (D * dt / (dx * dx)) * (u_antigo[1] - 2 * u_antigo[0] + u_antigo[nx - 1]);
        // O valor do último ponto (nx-1) depende do penúltimo (nx-2)
        u_novo[nx-1] = u_antigo[nx-1] - (c * dt / dx) * (u_antigo[nx-1] - u_antigo[nx-2])
                                       + (D * dt / (dx * dx)) * (u_antigo[0] - 2 * u_antigo[nx-1] + u_antigo[nx - 2]);

        // Atualiza o vetor de solução
        u_antigo = u_novo;
    }

    cout << "\nSimulação concluída. O tempo final é t = " << num_steps * dt << "." << endl;

    return 0;
}

