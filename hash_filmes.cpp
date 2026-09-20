#include "hash_filmes.hpp"
#include "dados.hpp"

TabelaHashFilmes::TabelaHashFilmes(size_t cap)
    : capacidade(cap), total_elementos(0){
        tabela.resize(0);
    }


TabelaHashFilmes::~TabelaHashFilmes(){
    for(size_t i = 0; i < capacidade; i++){
        NoHash *atual = tabela[i];
        while(atual != nullptr){
            NoHash* lixo = atual;
            atual = atual->prox;
            delete lixo;
        }
        tabela[i] = nullptr;
    }

}