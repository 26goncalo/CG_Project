#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <vector>
#include <cmath>

// Estruturas para armazenar vértices e faces
struct Vertex
{
    float x, y, z;
};

struct Face
{
    int v0, v1, v2, v3;
};

// Vetores globais para acumular dados da primitiva
std::vector<Vertex> vertices;
std::vector<Face> faces;

void printError(const std::string &message)
{
    std::cerr << "Erro: " << message << "\n";
}

void printPrimitiveInfo(const std::string &primitive, const std::string &outputFile)
{
    std::cout << primitive << ":\n";
    std::cout << "Arquivo de saída: " << outputFile << "\n";
}

// -----------------------------------BOX----------------------------------

void createBox(int half, int divisions)
{
    // FRONT FACE
    // Face frontal: z = half
    float step = (2.0f * half) / divisions;
    int offset = vertices.size();
    // Gerar vértices
    for (int j = 0; j <= divisions; ++j)
    {
        for (int i = 0; i <= divisions; ++i)
        {
            Vertex v;
            v.x = -half + i * step;
            v.y = -half + j * step;
            v.z = half;
            vertices.push_back(v);
        }
    }
    // Gerar faces (cada célula do grid)
    for (int j = 0; j < divisions; ++j)
    {
        for (int i = 0; i < divisions; ++i)
        {
            int v0 = offset + j * (divisions + 1) + i;
            int v1 = offset + j * (divisions + 1) + (i + 1);
            int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
            int v3 = offset + (j + 1) * (divisions + 1) + i;
            faces.push_back({v0, v1, v2, v3});
        }
    }

    // BACK FACE

    // Face traseira: z = -half
    step = (2.0f * half) / divisions;
    offset = vertices.size();
    for (int j = 0; j <= divisions; ++j)
    {
        for (int i = 0; i <= divisions; ++i)
        {
            Vertex v;
            v.x = -half + i * step;
            v.y = -half + j * step;
            v.z = -half;
            vertices.push_back(v);
        }
    }
    // Para a face traseira, invertemos a ordem para que a normal aponte para fora
    for (int j = 0; j < divisions; ++j)
    {
        for (int i = 0; i < divisions; ++i)
        {
            int v0 = offset + j * (divisions + 1) + i;
            int v1 = offset + (j + 1) * (divisions + 1) + i;
            int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
            int v3 = offset + j * (divisions + 1) + (i + 1);
            faces.push_back({v0, v1, v2, v3});
        }
    }

    // RIGHT FACE

    // Face direita: x = half
    // Para esta face usaremos coordenadas locais:
    // y varia de -half a half (de baixo para cima) e z varia de half a -half (da esquerda para a direita na vista)
    step = (2.0f * half) / divisions;
    offset = vertices.size();
    for (int j = 0; j <= divisions; ++j)
    {
        for (int i = 0; i <= divisions; ++i)
        {
            Vertex v;
            v.x = half;
            v.y = -half + j * step;
            v.z = half - i * step;
            vertices.push_back(v);
        }
    }
    for (int j = 0; j < divisions; ++j)
    {
        for (int i = 0; i < divisions; ++i)
        {
            int v0 = offset + j * (divisions + 1) + i;
            int v1 = offset + j * (divisions + 1) + (i + 1);
            int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
            int v3 = offset + (j + 1) * (divisions + 1) + i;
            faces.push_back({v0, v1, v2, v3});
        }
    }

    // LEFT FACE

    // Face esquerda: x = -half
    // Aqui: y varia de -half a half e z varia de -half a half
    step = (2.0f * half) / divisions;
    offset = vertices.size();
    for (int j = 0; j <= divisions; ++j)
    {
        for (int i = 0; i <= divisions; ++i)
        {
            Vertex v;
            v.x = -half;
            v.y = -half + j * step;
            v.z = -half + i * step;
            vertices.push_back(v);
        }
    }
    // Inverter a ordem para a face ter a normal apontando para fora
    for (int j = 0; j < divisions; ++j)
    {
        for (int i = 0; i < divisions; ++i)
        {
            int v0 = offset + j * (divisions + 1) + i;
            int v1 = offset + (j + 1) * (divisions + 1) + i;
            int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
            int v3 = offset + j * (divisions + 1) + (i + 1);
            // Ordem invertida: v0, v3, v2, v1
            faces.push_back({v0, v3, v2, v1});
        }
    }

    // TOP FACE

    // Face superior: y = half
    // Usamos x de -half a half e z de half a -half (para ter a ordem correta na vista de cima)
    step = (2.0f * half) / divisions;
    offset = vertices.size();
    for (int j = 0; j <= divisions; ++j)
    {
        for (int i = 0; i <= divisions; ++i)
        {
            Vertex v;
            v.x = -half + i * step;
            v.y = half;
            v.z = half - j * step;
            vertices.push_back(v);
        }
    }
    for (int j = 0; j < divisions; ++j)
    {
        for (int i = 0; i < divisions; ++i)
        {
            int v0 = offset + j * (divisions + 1) + i;
            int v1 = offset + j * (divisions + 1) + (i + 1);
            int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
            int v3 = offset + (j + 1) * (divisions + 1) + i;
            faces.push_back({v0, v1, v2, v3});
        }
    }

    // BOTTOM FACE

    // Face inferior: y = -half
    // Usamos x de -half a half e z de -half a half
    step = (2.0f * half) / divisions;
    offset = vertices.size();
    for (int j = 0; j <= divisions; ++j)
    {
        for (int i = 0; i <= divisions; ++i)
        {
            Vertex v;
            v.x = -half + i * step;
            v.y = -half;
            v.z = -half + j * step;
            vertices.push_back(v);
        }
    }
    // Ordem invertida para que a normal aponte para fora
    for (int j = 0; j < divisions; ++j)
    {
        for (int i = 0; i < divisions; ++i)
        {
            int v0 = offset + j * (divisions + 1) + i;
            int v1 = offset + (j + 1) * (divisions + 1) + i;
            int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
            int v3 = offset + j * (divisions + 1) + (i + 1);
            faces.push_back({v0, v3, v2, v1});
        }
    }
}

// -----------------------------------PLANE----------------------------------
// Cria um plano (quadrado) no plano XZ, centrado na origem, subdividido em X e Z
void createPlane(float length, int divisions)
{
    float half = length / 2.0f;
    float step = length / divisions;
    int offset = vertices.size();

    // Gerar vértices
    for (int j = 0; j <= divisions; ++j)
    {
        for (int i = 0; i <= divisions; ++i)
        {
            Vertex v;
            v.x = -half + i * step;
            v.y = 0;
            v.z = half - j * step;
            vertices.push_back(v);
        }
    }

    // Gerar faces (cada célula do grid)
    for (int j = 0; j < divisions; ++j)
    {
        for (int i = 0; i < divisions; ++i)
        {
            int v0 = offset + j * (divisions + 1) + i;
            int v1 = offset + j * (divisions + 1) + (i + 1);
            int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
            int v3 = offset + (j + 1) * (divisions + 1) + i;
            faces.push_back({v0, v1, v2, v3});
        }
    }
}

// -----------------------------------SPHERE----------------------------------
void createSphere(float radius, int slices, int stacks)
{
    // Regista o índice inicial para referência nas faces
    int offset = vertices.size();

    // Calcula os passos para os ângulos
    // beta varia de -pi/2 até pi/2, totalizando pi
    float betaStep = M_PI / stacks;
    // alpha varia de 0 até 2pi
    float alphaStep = 2.0f * M_PI / slices;

    // Gerar vértices
    // i -> percorre as "stacks" (latitude)
    // j -> percorre as "slices" (longitude)
    for (int i = 0; i <= stacks; ++i)
    {
        // beta varia de -pi/2 a pi/2
        float beta = -M_PI / 2 + i * betaStep;
        for (int j = 0; j <= slices; ++j)
        {
            float alpha = j * alphaStep;
            Vertex v;
            v.x = radius * cos(beta) * sin(alpha);
            v.y = radius * sin(beta);
            v.z = radius * cos(beta) * cos(alpha);
            vertices.push_back(v);
        }
    }

    // Gerar faces (cada célula do grid)
    // O grid tem (stacks+1) linhas e (slices+1) colunas de vértices
    for (int i = 0; i < stacks; ++i)
    {
        for (int j = 0; j < slices; ++j)
        {
            int first = offset + i * (slices + 1) + j;
            int second = first + (slices + 1);
            // Altere a ordem dos vértices para trocar a diagonal:
            faces.push_back({first, first + 1, second + 1, second});
        }
    }
}

// Função para escrever num ficheiro .3d
void writeFile(const std::string &outputFile)
{
    std::ofstream file("../models/" + outputFile);

    // Escreve os vértices
    file << "# Vertices\n";
    for (const auto &v : vertices)
    {
        file << "v " << v.x << " " << v.y << " " << v.z << "\n";
    }
    // Escreve as faces
    file << "\n# Faces\n";
    for (const auto &f : faces)
    {
        file << "f " << f.v0 << " " << f.v1 << " " << f.v2 << " " << f.v3 << "\n";
    }
    file.close();
    std::cout << "Ficheiro '" << outputFile << "' criado com sucesso!\n";
}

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

    printPrimitiveInfo("sphere", outputFile);
    std::cout << "Raio: " << radius << ", Slices: " << slices << ", Stacks: " << stacks << "\n";
    // Limpar os vetores para evitar dados de primitivas anteriores
    vertices.clear();
    faces.clear();
    // Criar o plano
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

    printPrimitiveInfo("plane", outputFile);
    std::cout << "Length: " << length << ", Divisions: " << divisions << "\n";

    // Limpar os vetores para evitar dados de primitivas anteriores
    vertices.clear();
    faces.clear();

    // Criar o plano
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

    printPrimitiveInfo("box", outputFile);
    std::cout << "Length: " << length << ", Divisions: " << divisions << "\n";

    vertices.clear();
    faces.clear();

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

    printPrimitiveInfo("cone", outputFile);
    std::cout << "Radius: " << radius << ", Height: " << height << ", Slices: " << slices << ", Stacks: " << stacks << "\n";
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
    else
    {
        printError("Primitiva inválida");
        std::cout << "    As primitivas válidas são 'plane', 'box', 'sphere' ou 'cone'\n";
    }

    return 0;
}