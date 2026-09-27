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
        t.tipo = titleType;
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
std::string remocao_espacos(const std::string &s){
    if(s.empty()) return "";
    int inicio = 0;
    while(inicio < s.size() && (s[inicio] == ' ' || s[inicio] == '\n' || s[inicio] == '\t')){
    inicio++;
    }
    if(inicio == s.size()) return "";
    int fim = s.size() - 1;
    while(fim >= inicio && (s[fim] == ' ' || s[fim] == '\n' || s[fim] == '\t')){
        fim--;
    }
    std::string resultado = s.substr(inicio, fim - inicio + 1);
    if(resultado == "\\N")
        return "";

    return resultado;
}
double converte_double(std:: string info){
    info = remocao_espacos(info);
    if(info.empty() || info == "\\N")
        return -1.0;
    return stod(info);
}
bool carregarCinemas(const std::string &caminho){
    std:: ifstream arquivo(caminho);
    if(!arquivo.is_open()){
        std:: cerr << "Falha ao abrir o arquivo: " << caminho << "\n";
        return false;
    }
    std:: string linha;
    if(!std::getline(arquivo,linha)){
        std::cerr << "Arquivo " << caminho << " vazio\n";
        return false;
    }
    while(std::getline(arquivo,linha)){
        if(linha.empty())
            continue;
        std::stringstream ss(linha);
        std::string Cinema_ID, Nome_do_Cinema, Coordenada_X, Coordenada_Y, Preço_Ingresso, Filmes_Em_Exibição;
        std::getline(ss, Cinema_ID, ',');
        std::getline(ss, Nome_do_Cinema, ',');
        std::getline(ss, Coordenada_X, ',');
        std::getline(ss, Coordenada_Y, ',');
        std::getline(ss, Preço_Ingresso, ',');
        //std::getline(ss, Filmes_Em_Exibição, ',');
        Cinema c;
        Cinema_ID = remocao_espacos(Cinema_ID);
        if(Cinema_ID.size() > 2 && Cinema_ID.rfind("cc", 0) == 0){
            c.id_cinema = std::stoi(Cinema_ID.substr(2));
        }else{
            c.id_cinema = -1;
        }
        c.nome = remocao_espacos(Nome_do_Cinema);
        c.posicao.x = converte_double(Coordenada_X);
        c.posicao.y = converte_double(Coordenada_Y);
        c.preco = converte_double(Preço_Ingresso);
        while(std::getline(ss, Filmes_Em_Exibição, ',')){
            Filmes_Em_Exibição = remocao_espacos(Filmes_Em_Exibição);
            if(Filmes_Em_Exibição.size() > 2 && Filmes_Em_Exibição.rfind("tt", 0) == 0){
                int id_filme = std::stoi(Filmes_Em_Exibição.substr(2));
                c.id_filme.push_back(id_filme);
            }
        }
        banco_cinemas.push_back(c);
    }
    return true;
}