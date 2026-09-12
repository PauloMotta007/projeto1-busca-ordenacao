#ifndef HASH_FILMES_HPP
#define HASH_FILMES_HPP
#include<string>
#include<vector>
#include<cstdint>
struct NoHash{
    std::string chave;
    NoHash *prox;
    std::vector<int>indice_filmes;
    NoHash(const std::string &k, int prime_indice)
    : chave(k), indice_filmes(1, prime_indice), prox(nullptr){}
};
class TabelaHashFilmes{
    private:
    std::vector<NoHash*> tabela;
    size_t capacidade, total_elementos;
    size_t funcaoHash(const std::string &chave) const;
    public:
    explicit TabelaHashFilmes(size_t cap = 10007); 
    //Vou definir a capacidade padrão nesse construtor
    //como sendo um primo grande que irá auxiliar no espalhamento do hash
    ~TabelaHashFilmes();
    void inserir(const std:: string &chave, int indice_fikme);

    const std::vector<int> *buscar(const std::string &chave) const;

    void construirIndice();
};


#endif