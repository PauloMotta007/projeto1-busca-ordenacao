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

class ArvoreIntervaloFilmes {
private:

    NoArvore* raiz;

public:
    // Construtor
    ArvoreIntervaloFilmes();

    // Destrutor
    ~ArvoreIntervaloFilmes();

    // Insere um valor referente ao ano ou duracao e o indice do filme
    void inserir(int chave, int indice_filme);

    // Constroi o indice percorrendo o banco de titulos
    void construirIndiceAno(const std::vector<Titulo> &banco_titulos);
    void construirIndiceDuracao(const std::vector<Titulo> &banco_titulos);

    // Consulta filmes dentro de um intervalo
    std::vector<int> buscarIntervalo(int valor_min, int valor_max) const;

    // Consulta filmes com base em um valor exato
    const std::vector<int>* buscarExato(int valor) const;
};

#endif