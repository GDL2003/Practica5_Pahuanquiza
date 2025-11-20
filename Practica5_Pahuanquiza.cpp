#include <iostream>
#include <vector>
#include <string>
#include <omp.h>
#include <chrono>

#define N 100000000 // Tamaño de la secuencia

const std::string PATTERN = "ATGC"; // Patrón a buscar
const int P_LEN = PATTERN.length();

using namespace std;

// Función para simular una secuencia grande
void generate_sequence(vector<char>& seq) {
    for (int i = 0; i < N - P_LEN; ++i) {
        seq[i] = "ATGC"[rand() % 4];
    }

    // Insertar el patrón cerca del final
    for (int i = 0; i < P_LEN; ++i) {
        seq[N - 10000 + i] = PATTERN[i];
    }
}

void run_search(int num_threads, const char* schedule_type, int chunk_size) {
    vector<char> dna_sequence(N);
    generate_sequence(dna_sequence);

    long long first_index = -1;

    omp_set_num_threads(num_threads);

    auto start = chrono::high_resolution_clock::now();

    // Aquí usamos directamente el schedule especificado
#pragma omp parallel for schedule(dynamic, chunk_size)
    for (int i = 0; i < N - P_LEN; ++i) {
        if (first_index != -1) continue;

        bool match = true;
        for (int j = 0; j < P_LEN; ++j) {
            if (dna_sequence[i + j] != PATTERN[j]) {
                match = false;
                break;
            }
        }

        if (match) {
#pragma omp critical
            {
                if (first_index == -1 || i < first_index) {
                    first_index = i;
                }
            }
        }
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

    cout << "Hilos: " << num_threads
        << ", Schedule: " << schedule_type
        << " (" << chunk_size << ")"
        << ", Tiempo: " << elapsed.count() << " s"
        << ", Posición: " << first_index << endl;
}

int main() {
    cout << "--- Búsqueda de Patrón en ADN (" << PATTERN << ") ---" << endl;

    // Ejecuciones con diferentes configuraciones
    run_search(2, "dynamic", 1000);
    run_search(4, "dynamic", 1000);
    run_search(8, "dynamic", 1000);
    run_search(16, "dynamic", 1000);

    return 0;
}
