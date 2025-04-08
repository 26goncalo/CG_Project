#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "parse_bezier.h"
#include "primitives.h"

ModeloBezier lerFicheiroBezier(const std::string &nomeFicheiro) {
    ModeloBezier modelo;
    std::ifstream ficheiro(nomeFicheiro);
    if (!ficheiro.is_open()) {
        std::cerr << "Erro ao abrir o ficheiro: " << nomeFicheiro << std::endl;
        return modelo;
    }

    std::string linha;

    // Ler número de patches
    if (std::getline(ficheiro, linha)) {
        std::istringstream ss(linha);
        ss >> modelo.numPatches;
    }

    // Ler índices dos patches
    for (int i = 0; i < modelo.numPatches; ++i) {
        if (std::getline(ficheiro, linha)) {
            std::istringstream ss(linha);
            std::vector<int> patch;
            int indice;
            while (ss >> indice) {
                patch.push_back(indice);
                if (ss.peek() == ',')
                    ss.ignore();
            }
            modelo.patches.push_back(patch);
        }
    }    

    // Ler número de pontos de controlo
    if (std::getline(ficheiro, linha)) {
        std::istringstream ss(linha);
        ss >> modelo.numPontosControlo;
    }

    // Ler pontos de controlo
    for (int i = 0; i < modelo.numPontosControlo; ++i) {
        if (std::getline(ficheiro, linha)) {
            std::istringstream ss(linha);
            Vertex ponto;
            char virgula;
            ss >> ponto.x >> virgula >> ponto.y >> virgula >> ponto.z;
            modelo.pontosControlo.push_back(ponto);
        }
    }

    ficheiro.close();
    return modelo;
}