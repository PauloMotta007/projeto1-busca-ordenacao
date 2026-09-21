#ifndef HASH_FILMES_HPP
#define HASH_FILMES_HPP
#include<string>
#include<vector>
#include<cstdint>
//Estrutura para os nós que vamos usar na tabela hash.
struct NoHash{
    std::string chave;
    NoHash *prox;
    std::vector<int>indice_filmes; //As posições dos titulos vamos armazenar nesse vetor
    NoHash(const std::string &k, int prime_indice)
    : chave(k), indice_filmes(1, prime_indice), prox(nullptr){}
};
//
class TabelaHashFilmes{
    private:
    std::vector<NoHash*> tabela;//Aqui é um vetor com tamanho da capacidade, na inicialização no arquivo .cpp inicie os Nohash* como nullptr, mas depois das disperões só vai ter esse valor se não caiu nenhum hash para aquele indice
    size_t capacidade, total_elementos;
    size_t funcaoHash(const std::string &chave) const;
    public:
    //Aqui tá explicit pq não quero que o tamanho de "cap" mude por acidente. Então, se der o tamanho, segue o tamanho, se não der, vai usar o 10007 por definição.
    explicit TabelaHashFilmes(size_t cap = 10007); 
    //Vou definir a capacidade padrão nesse construtor
    //como sendo um primo grande que irá auxiliar no espalhamento do hash
    ~TabelaHashFilmes();

    void inserir(const std:: string &chave, int indice_fikme);

    const std::vector<int> *buscar(const std::string &chave) const;
    //nessa função de construir indice a gnt vai armazenar os tipos e os generos, então cria uma variável temporária Titulo t e passa t.tipo para a função inserir e como são mais de um genero, vai ter que usar um for each aqui tbm
    void construirIndice();
};


#endif