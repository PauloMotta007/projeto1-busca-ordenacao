#include "arvore_busca.hpp"
#include "dados.hpp"

// Construtor de nos
NoArvore::NoArvore(int c, int indice) : chave(c), esquerda(nullptr), direita(nullptr) {
    indices_filmes.push_back(indice);
}

// Construtor da raiz da arvore
ArvoreBusca::ArvoreBusca() : raiz(nullptr) {}

// Destrutor
ArvoreBusca::~ArvoreBusca() {
    if (raiz == nullptr) return;
   
    std::vector<NoArvore*> pilha;
    pilha.push_back(raiz);

    while (!pilha.empty()) {
        NoArvore* atual = pilha.back();
        pilha.pop_back();

        if (atual->esquerda != nullptr) {
            pilha.push_back(atual->esquerda);
        }
        if (atual->direita != nullptr) {
            pilha.push_back(atual->direita);
        }
        delete atual;
    }
}

// Insercao na arvore
void ArvoreBusca::inserir(int chave, int indice_filme) {
    if (raiz == nullptr) {
        raiz = new NoArvore(chave, indice_filme);
        return;
    }

    NoArvore* atual = raiz;
    while (true) {
        if (chave < atual->chave) {
            if (atual->esquerda == nullptr) {
                atual->esquerda = new NoArvore(chave, indice_filme);
                break;
            }
            atual = atual->esquerda;
        } else if (chave > atual->chave) {
            if (atual->direita == nullptr) {
                atual->direita = new NoArvore(chave, indice_filme);
                break;
            }
            atual = atual->direita;
        } else {
            // Verifica chave duplicada e insere no vetor
            bool encontrado = false;
            size_t tamanho = atual->indices_filmes.size();
            for (size_t i = 0; i < tamanho; ++i) {
                if (atual->indices_filmes[i] == indice_filme) {
                    encontrado = true;
                    break;
                }
            }
            if (!encontrado) {
                atual->indices_filmes.push_back(indice_filme);
            }
            break;
        }
    }
}

// Construtor de indices
void ArvoreBusca::construirIndices(ArvoreBusca& arvore_anos, ArvoreBusca& arvore_duracoes) {
    size_t total = banco_titulos.size();
    for (size_t i = 0; i < total; ++i) {
        int ano = banco_titulos[i].ano;
        if (ano > 0) {
            arvore_anos.inserir(ano, static_cast<int>(i));
        }

        int duracao = banco_titulos[i].duracao;
        if (duracao > 0) {
            arvore_duracoes.inserir(duracao, static_cast<int>(i));
        }
    }
}

// Busca exata
const std::vector<int>* ArvoreBusca::buscarExato(int valor) const {
    // Retorna nullptr em caso de valor absurdo
    if (valor < 0 || valor > 2026) {
        return nullptr;
    }

    NoArvore* atual = raiz;
    while (atual != nullptr) {
        if (valor == atual->chave) {
            return &(atual->indices_filmes);
        } else if (valor < atual->chave) {
            atual = atual->esquerda;
        } else {
            atual = atual->direita;
        }
    }
    return nullptr;
}

// Busca por intervalo
std::vector<int> ArvoreBusca::buscarIntervalo(int valor_min, int valor_max) const {
    std::vector<int> resultado;

    // Retorna vetor vazio em caso de valores negativos absurdos
    if (valor_min > valor_max || valor_max < 0 || valor_min > 2026) {
        return resultado;
    }

    // Limitacao para evitar limites e buscas desnecessarias
    if (valor_min < 0)
        valor_min = 0;
    if (valor_max > 2026)
        valor_max = 2026;

    std::vector<NoArvore*> pilha;
    NoArvore* atual = raiz;

    while (atual != nullptr || !pilha.empty()) {
        while (atual != nullptr) {
            if (atual->chave < valor_min) {
                atual = atual->direita;
            } else {
                pilha.push_back(atual);
                atual = atual->esquerda;
            }
        }

        if (pilha.empty()) {
            break;
        }

        atual = pilha.back();
        pilha.pop_back();

        if (atual->chave > valor_max) {
            break;
        }

        size_t tamanho = atual->indices_filmes.size();
        for (size_t i = 0; i < tamanho; ++i) {
            resultado.push_back(atual->indices_filmes[i]);
        }

        if (atual->chave == 2026) {
            break;
        }

        atual = atual->direita;

    }

    return resultado;
}

// Busca de valor exato ou sucessor mais proximo pra correcao de ids nos cinemas
int ArvoreBusca::buscarSucessor(int valor) const {
    NoArvore* atual = raiz;
    int sucessor = -1;

    while (atual != nullptr) {
        if (atual->chave == valor) {
            return atual->chave;            // Encontra o id exato
        } 
        else if (atual->chave > valor) {
            sucessor = atual->chave;        // Encontra um sucessor valido  
            atual = atual->esquerda;        // Tenta achar um valor ainda mais proximo a esquerda
        } 
        else {
            atual = atual->direita;         // Se atual e menor, vai pra a direita
        }
    }

    return sucessor;
}