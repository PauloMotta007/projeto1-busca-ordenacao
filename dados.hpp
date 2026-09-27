#ifndef DADOS_HPP
#define DADOS_HPP

#include <vector>
#include <string>
using std::string;
using std::vector;

struct coordenada2d{
    double x, y;
};

struct Cinema{
    string nome;
    int id_cinema;
    vector<int> id_filme;
    double preco;
    coordenada2d posicao;
};
struct Titulo{
    int id;
    string titulo;
    string tipo;
    string primary_titulo;
    int ano, duracao;
    vector<string> genero;
};

extern std:: vector<Titulo> banco_titulos;
extern std:: vector<Cinema> banco_cinemas;

#endif