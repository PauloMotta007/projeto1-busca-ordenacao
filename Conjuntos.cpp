#include "Conjuntos.hpp"

std::vector<int> intersecao(const std::vector<int> &a, const std::vector<int> &b){
    std::vector<int> resultante;
    size_t i = 0, j = 0;
    while(i < a.size() && j < b.size()){
        if(a[i] == b[j]){
            resultante.push_back(a[i]);
            i++;
            j++;
        }else if(a[i] < b[j]){
            i++;
        }else{
            j++;
        }
    }
    return resultante;
}

std::vector<int> uniao(const std::vector<int> &a, std::vector<int> &b){
    std::vector<int> resultante;
    size_t i = 0, j =0;
    while(i < a.size() && j < b.size()){
        if(a[i] == b[i]){
            resultante.push_back(a[i]);
        }else if(a[i] < b[i]){
            resultante.push_back(a[i]);
            i++;
        }else{
            resultante.push_back(b[i]);
            j++;
        }
    }
    //caso as listas sejam de tamanhos diferentes (bem provável) eu termino de percorrer elas e acrescento o que sobra no vetor
    while(i<a.size()){
        resultante.push_back(a[i]);
        i++;
    }
    while(j< b.size()){
        resultante.push_back(b[j]);
        j++;
    }
}