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
            // Índices para a face superior
            int v0 = offset + j * (divisions + 1) + i;
            int v1 = offset + j * (divisions + 1) + (i + 1);
            int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
            int v3 = offset + (j + 1) * (divisions + 1) + i;

            // Adicionar face superior
            faces.push_back({v0, v1, v2, v3});

            // Índices para a face inferior
            int v4 = v3; // Vértice inferior 1
            int v5 = v2; // Vértice inferior 2
            int v6 = v1; // Vértice inferior 3
            int v7 = v0; // Vértice inferior 4

            // Adicionar face inferior
            faces.push_back({v4, v5, v6, v7});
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

// -----------------------------------CONE----------------------------------
void createCone(float bottomRadius, float height, int slices, int stacks)
{
    int offset;

    // -----------------------------------
    // LATERAL: gera a superfície lateral do cone
    // Para cada nível (stack) a partir de 0 até stacks,
    // o raio é interpolado linearmente de bottomRadius (na base, i=0)
    // até 0 (no vértice, i=stacks).
    offset = vertices.size();
    for (int i = 0; i <= stacks; i++)
    {
        float t = (float)i / stacks;      // t varia de 0 (base) a 1 (vértice)
        float r = bottomRadius * (1 - t); // raio diminui linearmente
        float y = height * t;             // altura atual
        for (int j = 0; j <= slices; j++)
        {
            float angle = j * 2.0f * M_PI / slices;
            Vertex v;
            v.x = r * sin(angle);
            v.y = y;
            v.z = r * cos(angle);
            vertices.push_back(v);
        }
    }

    // Gera as faces laterais como quads
    for (int i = 0; i < stacks; i++)
    {
        for (int j = 0; j < slices; j++)
        {
            int first = offset + i * (slices + 1) + j;
            int second = first + (slices + 1);
            // A face é definida pelos vértices:
            // (first, first+1, second+1, second)
            faces.push_back({first, first + 1, second + 1, second});
        }
    }

    // -----------------------------------
    // BASE: gera o disco da base do cone (no plano XZ, y=0)
    // Primeiro, adiciona o vértice central da base.
    offset = vertices.size();
    Vertex center;
    center.x = 0;
    center.y = 0; // Base no plano XZ
    center.z = 0;
    vertices.push_back(center);
    int centerIndex = offset; // índice do vértice central

    // Gera os vértices da borda da base
    for (int j = 0; j <= slices; j++)
    {
        float angle = j * 2.0f * M_PI / slices;
        Vertex v;
        v.x = bottomRadius * cos(angle);
        v.y = 0; // base no plano XZ
        v.z = bottomRadius * sin(angle);
        vertices.push_back(v);
    }

    // Como a estrutura Face espera 4 índices, armazenamos o triângulo duplicando o último vértice.
    for (int j = 0; j < slices; j++)
    {
        int p0 = centerIndex;
        int p1 = centerIndex + 1 + j;
        int p2 = centerIndex + 1 + ((j + 1) % (slices + 1));
        // Armazenamos o triângulo como uma "face" com o último vértice duplicado.
        faces.push_back({p0, p1, p2, p2});
    }
}

// -----------------------------------CYLINDER----------------------------------
void createCylinder(float radius, float height, int slices)
{
    int offset;
    float angle;
    float halfHeight = height / 2.0f;

    // 1. Superfície Lateral (entre y = -halfHeight e y = +halfHeight)
    offset = vertices.size();
    // Para fechar o círculo, usamos (slices+1) vértices para cada anel
    for (int i = 0; i <= slices; i++) {
        angle = i * 2.0f * M_PI / slices;
        float x = radius * sin(angle);
        float z = radius * cos(angle);
        // Vértice da base (y = -halfHeight)
        Vertex v;
        v.x = x;
        v.y = -halfHeight;
        v.z = z;
        vertices.push_back(v);
        // Vértice do topo (y = +halfHeight)
        v.y = halfHeight;
        vertices.push_back(v);
    }
    // Cria as faces laterais: cada "fatia" gera um quad
    for (int i = 0; i < slices; i++) {
        int v0 = offset + 2 * i;           // base do slice i
        int v1 = offset + 2 * (i + 1);       // base do slice i+1
        int v2 = offset + 2 * (i + 1) + 1;   // topo do slice i+1
        int v3 = offset + 2 * i + 1;         // topo do slice i
        faces.push_back({ v0, v1, v2, v3 });
    }

    // 2. Disco Superior (tampa) - no plano y = +halfHeight
    offset = vertices.size();
    Vertex topCenter = { 0, halfHeight, 0 };
    vertices.push_back(topCenter);
    int topCenterIndex = offset;
    for (int i = 0; i <= slices; i++) {
        angle = i * 2.0f * M_PI / slices;
        Vertex v;
        v.x = radius * sin(angle);
        v.y = halfHeight;
        v.z = radius * cos(angle);
        vertices.push_back(v);
    }
    for (int i = 0; i < slices; i++) {
        int v1 = topCenterIndex + 1 + i;
        int v2 = topCenterIndex + 1 + i + 1;
        // Para triângulo, duplicamos o último índice
        faces.push_back({ topCenterIndex, v1, v2, v2 });
    }

    // 3. Disco Inferior (base) - no plano y = -halfHeight
    offset = vertices.size();
    Vertex bottomCenter = { 0, -halfHeight, 0 };
    vertices.push_back(bottomCenter);
    int bottomCenterIndex = offset;
    for (int i = 0; i <= slices; i++) {
        angle = i * 2.0f * M_PI / slices;
        Vertex v;
        v.x = radius * sin(angle);
        v.y = -halfHeight;
        v.z = radius * cos(angle);
        vertices.push_back(v);
    }
    // Cria os triângulos para o disco inferior.
    // Inverte a ordem para que a normal aponte para baixo
    for (int i = 0; i < slices; i++) {
        int v1 = bottomCenterIndex + 1 + i;
        int v2 = bottomCenterIndex + 1 + i + 1;
        faces.push_back({ bottomCenterIndex, v2, v1, v1 });
    }
}


// ---------------------------------------------------------------------------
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

    vertices.clear();
    faces.clear();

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
    faces.clear();

    createCylinder(radius, height, slices);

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
    else
    {
        printError("Primitiva inválida");
        std::cout << "    As primitivas válidas são 'plane', 'box', 'sphere', 'cone' ou 'cylinder'\n";
    }

    return 0;
}