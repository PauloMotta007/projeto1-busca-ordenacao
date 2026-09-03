#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
using std::cout;
using std::string;
using std::cin;
using std::vector;


struct Titulo{
    int id;
    string titulo;
    string primary_titulo;
    int ano, duracao;
    vector<string> genero;
};

int main() {
    std::ifstream arquivo("filmesCrop.txt");

    if (!arquivo.is_open()) {
        std::cerr << "Erro ao abrir o arquivo!\n";
        return 1;
    }

    std::unordered_map<std::string, int> contagem_tipos;
    std::unordered_map<std::string, int> contagem_generos;

    std::string linha;
    
//pular cabeçalho
    if (!std::getline(arquivo, linha)) {
        std::cerr << "Arquivo vazio!\n";
        return 1;
    }

    long long total_registros = 0;

    while (std::getline(arquivo, linha)) {
        std::stringstream ss(linha);
        std::string campo;
        
        std::string tconst, titleType, primaryTitle, originalTitle;
        std::string isAdult, startYear, endYear, runtimeMinutes, genres;

        // Extrai as 9 colunas separadas por tabulação '\t'
        std::getline(ss, tconst, '\t');
        std::getline(ss, titleType, '\t');
        std::getline(ss, primaryTitle, '\t');
        std::getline(ss, originalTitle, '\t');
        std::getline(ss, isAdult, '\t');
        std::getline(ss, startYear, '\t');
        std::getline(ss, endYear, '\t');
        std::getline(ss, runtimeMinutes, '\t');
        std::getline(ss, genres, '\t');

        // Contabiliza a categoria / tipo
        if (!titleType.empty()) {
            contagem_tipos[titleType]++;
        }

        // Contabiliza os gêneros (podem ser múltiplos separados por vírgula)
        if (!genres.empty() && genres != "\\N") {
            std::stringstream ss_generos(genres);
            std::string gen;
            while (std::getline(ss_generos, gen, ',')) {
                contagem_generos[gen]++;
            }
        }

        total_registros++;
    }

    arquivo.close();

    // Exibição dos resultados
    std::cout << "Total de registros processados: " << total_registros << "\n\n";

    std::cout << "=== CATEGORIAS / TIPOS (" << contagem_tipos.size() << ") ===\n";
    for (const auto& par : contagem_tipos) {
        std::cout << par.first << ": " << par.second << "\n";
    }

    std::cout << "\n=== GENEROS (" << contagem_generos.size() << ") ===\n";
    for (const auto& par : contagem_generos) {
        std::cout << par.first << ": " << par.second << "\n";
    }

    return 0;
}