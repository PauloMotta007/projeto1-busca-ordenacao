#include "arvore_busca.hpp"
#include "dados.hpp"

// Construtor de nos
NoArvore::NoArvore(int c, int indice) : chave(c), esquerda(nullptr), direita(nullptr) {
    indices_filmes.push_back(indice);
}

// Construtor da raiz da arvore
ArvoreIntervaloFilmes::ArvoreIntervaloFilmes() : raiz(nullptr) {}

// Destrutor
ArvoreIntervaloFilmes::~ArvoreIntervaloFilmes() {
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
void ArvoreIntervaloFilmes::inserir(int chave, int indice_filme) {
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
            // Verifica chave duplicada e insere no vetor caso seja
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

// Constroi o indice com base no ano
void ArvoreIntervaloFilmes::construirIndiceAno() {
    for (size_t i = 0; i < banco_titulos.size(); ++i) {
        int ano = banco_titulos[i].ano; 
        if (ano > 0) {
            inserir(ano, static_cast<int>(i));
        }
    }
}

// Constroi o indice com base na duracao
void ArvoreIntervaloFilmes::construirIndiceDuracao() {
    for (size_t i = 0; i < banco_titulos.size(); ++i) {
        int duracao = banco_titulos[i].duracao; 
        if (duracao > 0) {
            (duracao, static_cast<int>(i));
        }
    }
}

// Busca exata
const std::vector<int>* ArvoreIntervaloFilmes::buscarExato(int valor) const {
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
std::vector<int> ArvoreIntervaloFilmes::buscarIntervalo(int valor_min, int valor_max, char identificador) const {
    std::vector<int> resultado;
    std::vector<NoArvore*> pilha;
    NoArvore* atual = raiz;
    if((identificador == 'A' || identificador == 'a') && valor_min < 1000)
        valor_min = 1000;
    if((identificador == 'D' || identificador == 'd') && valor_max > 1000)
        valor_max = 1000;
        

    while (atual != nullptr || !pilha.empty()) {
        // Desce pra esquerda eliminando valores menores que o minimo
        while (atual != nullptr) {
            if (atual->chave < valor_min) {
                atual = atual->direita;
            } else {
                pilha.push_back(atual);
                atual = atual->esquerda;
            }
        }

        atual = pilha.back();
        pilha.pop_back();

        // Encerra a busca caso ultrapasse o maximo
        if (atual->chave > valor_max) {
            break;
        }

        // Insere os valores no vetor resultado
        size_t tamanho = atual->indices_filmes.size();
        for (size_t i = 0; i < tamanho; ++i) {
            resultado.push_back(atual->indices_filmes[i]);
        }

        atual = atual->direita;
    }

    return resultado;
}
