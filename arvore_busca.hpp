#ifndef ARVORE_BUSCA_HPP
#define ARVORE_BUSCA_HPP

#include <vector>
#include "dados.hpp"

// Estrutura da arvore
struct NoArvore {
    int chave;                         // Ano ou duracao
    std::vector<int> indices_filmes;   // Lista de indices
    NoArvore* esquerda;
    NoArvore* direita;

    NoArvore(int c, int indice);
};

class ArvoreBusca {
private:
    NoArvore* raiz;

public:
    // Construtor
    ArvoreBusca();

    // Destrutor
    ~ArvoreBusca();

    // Insere um valor na arvore
    void inserir(int chave, int indice_filme);

    // Contrutor de indices
    static void construirIndices(ArvoreBusca& arvore_anos, ArvoreBusca& arvore_duracoes);

    // Consulta filmes dentro de um intervalo fechado
    std::vector<int> buscarIntervalo(int valor_min, int valor_max) const;

    // Consulta filmes com base em um valor exato
    const std::vector<int>* buscarExato(int valor) const;

    // Encontrar o id exato ou o sucessor
    int buscarSucessor(int valor) const;
};

#endif
