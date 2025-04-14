#ifndef PARSE_BEZIER_H
#define PARSE_BEZIER_H

#include <vector>
#include <string>
#include "primitives.h"


// Estrutura principal do modelo (contém todos os patches e pontos de controle)
struct ModeloBezier
{
    int numPatches;
    std::vector<std::vector<int>> patches;
    int numPontosControlo;
    std::vector<Vertex> pontosControlo;
};

// Declaração da função que lê o ficheiro .bezier
ModeloBezier lerFicheiroBezier(const std::string &nomeFicheiro);

#endif // PARSE_BEZIER_H