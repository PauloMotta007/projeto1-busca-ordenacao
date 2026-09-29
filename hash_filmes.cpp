#include "hash_filmes.hpp"
#include "dados.hpp"

TabelaHashFilmes::TabelaHashFilmes(size_t cap)
    : capacidade(cap), total_elementos(0){
        tabela.resize(capacidade, nullptr);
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
size_t TabelaHashFilmes::funcaoHash(const std::string &chave) const {
    unsigned long hash = 5128;
    for(char c : chave){
        // O uso do valor do hash e a multiplicação por 33 são recomendações do algoritmo djb
        hash = (hash * 33) + static_cast<unsigned char>(c);
        //Devido a base Imdb estar em inglês, não acho que terá caracteres especiais, mas o uso do unsigned evita correr esse risco
    }
    return hash % capacidade;
}

void TabelaHashFilmes::inserir(const std::string &chave, int indice_filme) {
    // Encontra a posição da chave no vetor
    size_t indice = funcaoHash(chave);
    
    // Pega o primeiro elemento da lista na posição 
    NoHash *atual = tabela[indice];

    // Percorre a lista pra verificar se a chave já existe
    while (atual != nullptr) {
        if (atual->chave == chave) {
            // Verifica se o índice já foi adicionado
            bool encontrado = false;
            for (int id : atual->indice_filmes) {
                if (id == indice_filme) {
                    encontrado = true;
                    break;
                }
            }
            // Adiciona o filme a lista
            if (!encontrado) {
                atual->indice_filmes.push_back(indice_filme);
            }
            return;
        }
        atual = atual->prox;
    }

    // Cria um nó caso a chave não exista ainda
    NoHash *novo_no = new NoHash(chave, indice_filme);
    
    // Inserção na lista encadeada
    novo_no->prox = tabela[indice];
    tabela[indice] = novo_no;
    
    // Atualiza o contador total de elementos
    total_elementos++;
}

const std::vector<int> *TabelaHashFilmes::buscar(const std::string &chave) const {
    // Encontra o índice do correspondente à chave
    size_t indice = funcaoHash(chave);
    
    // Pega o primeiro nó da lista na posição
    NoHash *atual = tabela[indice];

    // Percorre a lista procurando pela chave
    while (atual != nullptr) {
        if (atual->chave == chave) {
            // Retorna o ponteiro para o vetor com os índices dos filmes caso ache
            return &(atual->indice_filmes);
        }
        atual = atual->prox;
    }

    // Retorna nullptr caso não encontre 
    return nullptr; 
}

void TabelaHashFilmes::construirIndice() {
    for (size_t i = 0; i < banco_titulos.size(); i++) {
        const Titulo &t = banco_titulos[i];
        //inserindo por tipo
        if (!t.tipo.empty()) {
            inserir(t.tipo, static_cast<int>(i));
        }
        //inserindo por genero
        for (const std::string &genero : t.genero) {
            if (!genero.empty()) {
                inserir(genero, static_cast<int>(i));
            }
        }
    }
}