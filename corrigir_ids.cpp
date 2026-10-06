#include <vector>
#include <algorithm>
#include "dados.hpp"

// Função para corrigir os ids de filmes nao existentes nos cinemas
void corrigirCinemas() {

    if (banco_titulos.empty() || banco_cinemas.empty()) {
        return;
    }

    // Cria um vetor ordenado com os ids dos títulos existentes
    std::vector<int> ids_titulos;
    ids_titulos.reserve(banco_titulos.size());
    
    for (const auto& titulo : banco_titulos) {
        ids_titulos.push_back(titulo.id);
    }
    
    // Ordena os ids
    std::sort(ids_titulos.begin(), ids_titulos.end());

    // Percorre cada cinema e valida os ids
    for (auto& cinema : banco_cinemas) {
        for (int& id_filme : cinema.id_filme) {
            
            // Busca pelo id
            int inicio = 0;
            int fim = static_cast<int>(ids_titulos.size()) - 1;
            int id_novo = -1; // Usei -1 por ser um valor garantido de nao ser utilizado

            while (inicio <= fim) {
                int meio = inicio + (fim - inicio) / 2;

                if (ids_titulos[meio] == id_filme) {
                    id_novo = ids_titulos[meio];  // Caso ele ache o id exato que estava buscando
                    break;
                } 
                else if (ids_titulos[meio] > id_filme) {
                    id_novo = ids_titulos[meio];  // Acha um id para substituir[cite: 1]
                    fim = meio - 1;                // Continua a procurar um ainda mais proximo na esqurda
                } 
                else {
                    inicio = meio + 1;             // Se o id for menor, volta pra direita
                }
            }

            // Atualiza o id do cinema caso tenha encontrado o id exato ou um proximo
            if (id_novo != -1) {
                id_filme = id_novo;
            }
        }
    }
}