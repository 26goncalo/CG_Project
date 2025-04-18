#include "filewriter.h"
#include "primitives.h"
#include <fstream>
#include <iostream>
#include <string>

void writeFile(const std::string &outputFile)
{
    std::ofstream file("../../models/" + outputFile);
    if (!file)
    {
        std::cerr << "Erro ao abrir o ficheiro para escrita.\n";
        return;
    }
    // Escreve os vértices
    file << "# Vertices\n";
    for (const auto &v : vertices)
    {
        file << "v " << v.x << " " << v.y << " " << v.z << "\n";
    }
    // Escreve as normais
    file << "\n# Normais\n";
    for (const auto &n : normals)
    {
        file << "n " << n.x << " " << n.y << " " << n.z << "\n";
    }
    // Escreve as coordenadas u, v
    file << "\n# Coordenadas\n";
    for (const auto &c : coordenadas)
    {
        file << "c " << c.u << " " << c.v << "\n";
    }
    // Escreve as faces
    file << "\n# Faces\n";
    for (const auto &f : faces)
    {
        file << "f " << f.v0 << " " << f.v1 << " " << f.v2 << " " << f.v3 << "\n";
    }
    file.close();
}
