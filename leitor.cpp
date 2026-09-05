#include "leitor.hpp"
#include <iostream>
#include <fstream>
#include "dados.hpp"
#include <sstream>
#include <string>

static int converte_para_inteiro(const std::string &campo){
    if(campo.empty() || campo == "\\N"){
        return -1;
    }else{
            return std::stoi(campo);
        }
}
bool carregarTitulos(const std::string &caminho){
    std:: ifstream arquivo(caminho);
    if(!arquivo.is_open()){
        std:: cerr << "Erro ao abrir arquivo: "<< caminho << "\n";
        return false;
    }
    std::string linha;
    if(!std::getline(arquivo,linha)){
        std::cerr << "Arquivo vazio";
        return false;
    }
    while(std::getline(arquivo, linha)){
        std:: stringstream ss(linha);
        std::string tconst, titleType, primaryTitle, originalTitle, isAdult, startYear, endYear, runtimeMinutes, genres;
        std::getline(ss, tconst, '\t');
        std::getline(ss, titleType, '\t');
        std::getline(ss, primaryTitle, '\t');
        std::getline(ss, originalTitle, '\t');
        std::getline(ss, isAdult, '\t');
        std::getline(ss, startYear, '\t');
        std::getline(ss, endYear, '\t');
        std::getline(ss, runtimeMinutes, '\t');
        std::getline(ss, genres, '\t');

        Titulo t;
        if(tconst.size() > 2 && tconst.rfind("tt", 0) == 0){
            t.id = std::stoi(tconst.substr(2));
        }else{
            t.id = -1;
        }
        t.titulo = originalTitle;
        t.primary_titulo = primaryTitle;
        t.ano = converte_para_inteiro(startYear);
        t.duracao = converte_para_inteiro(runtimeMinutes);
        if(genres != "\\N" && !genres.empty()){
            std::stringstream ss_generos(genres);
            std::string generos;
            while(std::getline(ss_generos, generos, ',')){
                t.genero.push_back(generos);
            }
        }
        banco_titulos.push_back(t);
    }
    return true;
}