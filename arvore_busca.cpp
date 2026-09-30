#include "arvore_busca.hpp"
#include "dados.hpp"
#include <algorithm>

// Construtor
ArvoreIntervaloFilmes::ArvoreIntervaloFilmes() {}

// Insere ordenadamente na árvore mantendo os índices de filmes
void ArvoreIntervaloFilmes::inserir(int chave, int indice_filme) {
    std::vector<int> &vetor_indices = indice_arvore[chave];
    
    // Verifica se existe uma chave duplicada
    bool encontrado = false;
    for (int id : vetor_indices) {
        if (id == indice_filme) {
            encontrado = true;
            break;
        }
    }
    if (!encontrado) {
        vetor_indices.push_back(indice_filme);
    }
}

// Constrói o índice com base no ano
void ArvoreIntervaloFilmes::construirIndiceAno(const std::vector<Titulo> &banco_titulos) {
    for (size_t i = 0; i < banco_titulos.size(); ++i) {
        int ano = banco_titulos[i].ano; 
        if (ano > 0) {
            inserir(ano, static_cast<int>(i));
        }
    }
}

// Constrói o índice com base na duração
void ArvoreIntervaloFilmes::construirIndiceDuracao(const std::vector<Titulo> &banco_titulos) {
    for (size_t i = 0; i < banco_titulos.size(); ++i) {
        int duracao = banco_titulos[i].duracao; 
        if (duracao > 0) {
            inserir(duracao, static_cast<int>(i));
        }
    }
}

// Busca exata por um valor específico
const std::vector<int>* ArvoreIntervaloFilmes::buscarExato(int valor) const {
    auto it = indice_arvore.find(valor);
    if (it != indice_arvore.end()) {
        return &(it->second);
    }
    return nullptr;
}

// Busca por intervalo de dois valores
std::vector<int> ArvoreIntervaloFilmes::buscarIntervalo(int valor_min, int valor_max) const {
    std::vector<int> resultados_combinados;

    // Percorre a árvore verificando cada elemento
    for (auto it = indice_arvore.begin(); it != indice_arvore.end(); ++it) {
        int chave = it->first;

        // Encerra o loop caso passe do valor máximo 
        if (chave > valor_max) {
            break;
        }

        // Adiciona ao vetor caso esteja dentro do intervalo
        if (chave >= valor_min) {
            const std::vector<int> &indices_filmes = it->second;
        
            // Acumula os índices no vetor resultado
            resultados_combinados.insert(
                resultados_combinados.end(), 
                indices_filmes.begin(), 
                indices_filmes.end()
            );
        }
    }

    return resultados_combinados;
}
