#include <iostream>
#include <string>
#include "primitives.h"
#include "filewriter.h"
#include "utils.h"
#include "parse_bezier.h"

// Funções para tratar os argumentos
int handleSphere(int argc, char *argv[])
{
    if (argc != 6)
    {
        printError("Número de argumentos inválidos para 'sphere'");
        return -1;
    }
    int radius = std::stoi(argv[2]);
    int slices = std::stoi(argv[3]);
    int stacks = std::stoi(argv[4]);
    std::string outputFile = argv[5];

    vertices.clear();
    coordenadas.clear();
    faces.clear();
    normals.clear();
    createSphere(radius, slices, stacks);
    writeFile(outputFile);
    return 0;
}

int handlePlane(int argc, char *argv[])
{
    if (argc != 5)
    {
        printError("Número de argumentos inválidos para 'plane'");
        return -1;
    }
    int length = std::stoi(argv[2]);
    int divisions = std::stoi(argv[3]);
    std::string outputFile = argv[4];

    vertices.clear();
    coordenadas.clear();
    faces.clear();
    normals.clear();
    createPlane(length, divisions);
    writeFile(outputFile);
    return 0;
}

int handleBox(int argc, char *argv[])
{
    if (argc != 5)
    {
        printError("Número de argumentos inválidos para 'box'");
        return -1;
    }
    int length = std::stoi(argv[2]);
    int divisions = std::stoi(argv[3]);
    std::string outputFile = argv[4];

    vertices.clear();
    coordenadas.clear();
    faces.clear();
    normals.clear();
    float half = length / 2.0f;
    createBox(half, divisions);
    writeFile(outputFile);
    return 0;
}

int handleCone(int argc, char *argv[])
{
    if (argc != 7)
    {
        printError("Número de argumentos inválidos para 'cone'");
        return -1;
    }
    int radius = std::stoi(argv[2]);
    int height = std::stoi(argv[3]);
    int slices = std::stoi(argv[4]);
    int stacks = std::stoi(argv[5]);
    std::string outputFile = argv[6];

    vertices.clear();
    coordenadas.clear();
    faces.clear();
    normals.clear();
    createCone(radius, height, slices, stacks);
    writeFile(outputFile);
    return 0;
}

int handleCylinder(int argc, char *argv[])
{
    if (argc != 6)
    {
        printError("Número de argumentos inválidos para 'cylinder'");
        return -1;
    }
    int radius = std::stoi(argv[2]);
    int height = std::stoi(argv[3]);
    int slices = std::stoi(argv[4]);
    std::string outputFile = argv[5];

    vertices.clear();
    coordenadas.clear();
    faces.clear();
    normals.clear();
    createCylinder(radius, height, slices);
    writeFile(outputFile);
    return 0;
}

int handleTorus(int argc, char *argv[])
{
    if (argc != 7)
    {
        printError("Número de argumentos inválidos para 'torus'");
        return -1;
    }
    float majorRadius = std::stof(argv[2]);
    float minorRadius = std::stof(argv[3]);
    int slices = std::stoi(argv[4]);
    int stacks = std::stoi(argv[5]);
    std::string outputFile = argv[6];

    vertices.clear();
    coordenadas.clear();
    faces.clear();
    normals.clear();
    createTorus(majorRadius, minorRadius, slices, stacks);
    writeFile(outputFile);
    return 0;
}

int handleBezier(int argc, char *argv[])
{
    if (argc != 5)
    {
        printError("Número de argumentos inválidos para 'bezier'");
        return -1;
    }
    std::string control_pointsFile = argv[2];
    int tesselationLevel = std::stoi(argv[3]);
    std::string outputFile = argv[4];

    vertices.clear();
    coordenadas.clear();
    faces.clear();
    normals.clear();
    ModeloBezier model = lerFicheiroBezier("../../patches/" + control_pointsFile);
    createBezierPatches(model.patches, model.pontosControlo, tesselationLevel);
    writeFile(outputFile);
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printError("Nenhuma primitiva especificada");
        return -1;
    }

    std::string primitive = argv[1];

    if (primitive == "box")
    {
        if (handleBox(argc, argv) == -1)
            return -1;
    }
    else if (primitive == "plane")
    {
        if (handlePlane(argc, argv) == -1)
            return -1;
    }
    else if (primitive == "sphere")
    {
        if (handleSphere(argc, argv) == -1)
            return -1;
    }
    else if (primitive == "cone")
    {
        if (handleCone(argc, argv) == -1)
            return -1;
    }
    else if (primitive == "cylinder")
    {
        if (handleCylinder(argc, argv) == -1)
            return -1;
    }
    else if (primitive == "torus")
    {
        if (handleTorus(argc, argv) == -1)
            return -1;
    }
    else if (primitive == "bezier")
    {
        if (handleBezier(argc, argv) == -1)
            return -1;
    }
    else
    {
        printError("Primitiva inválida");
        std::cout << "    As primitivas válidas são 'plane', 'box', 'sphere', 'cone', 'cylinder', 'torus' ou 'bezier'\n";
    }
    return 0;
}
