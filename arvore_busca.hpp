#ifndef ARVORE_BUSCA_HPP
#define ARVORE_BUSCA_HPP

#include <vector>
#include <map>


class ArvoreIntervaloFilmes {
private:
    // Mapeia uma chave de ano ou duração para uma lista de índices dos filmes
    std::map<int, std::vector<int>> indice_arvore;

public:
    // Construtor
    ArvoreIntervaloFilmes();

    // Insere um valor referente ao ano ou duração e o índice do filme
    void inserir(int chave, int indice_filme);

    // Constrói o índice percorrendo o banco de títulos
    void construirIndiceAno(const std::vector<Titulo> &banco_titulos);
    void construirIndiceDuracao(const std::vector<Titulo> &banco_titulos);

    // Consulta filmes dentro de um intervalo fechado
    std::vector<int> buscarIntervalo(int valor_min, int valor_max) const;

    // Consulta filmes para um valor numérico exato
    const std::vector<int>* buscarExato(int valor) const;
};

#endif
