#include "corrigir_ids.hpp"
#include "arvore_busca.hpp"
#include "dados.hpp"

void corrigirCinemas() {
    // Encerra caso vazio
    if (banco_titulos.empty() || banco_cinemas.empty()) {
        return;
    }

    // Declara e constroi a arvore de busca de ids dos titulos
    ArvoreBusca arvore_ids;
    
    size_t total_titulos = banco_titulos.size();
    for (size_t i = 0; i < total_titulos; ++i) {
        int id_filme = banco_titulos[i].id;
        arvore_ids.inserir(id_filme, static_cast<int>(i));
    }

    // Percorre os cinemas e corrige os ids que nao existem
    for (auto& cinema : banco_cinemas) {
        for (int& id_filme : cinema.id_filme) {
            
            // Procura o ID exato ou o sucessor (codigo maior mais proximo) na arvore
            int id_novo = arvore_ids.buscarSucessor(id_filme);
            
            // Se encontrar um sucessor valido, atualiza a referencia no cinema
            if (id_novo != -1) {
                id_filme = id_novo;
            }
        }
    }
}