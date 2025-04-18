#ifndef PRIMITIVES_H
#define PRIMITIVES_H

#include <vector>

// Estruturas para armazenar vértices, faces e coordenadas
struct Vertex
{
    float x, y, z;
};

struct Face
{
    int v0, v1, v2, v3;
};

struct Coordenada
{
    float u, v;
};

// Vetores globais para acumular dados da primitiva
extern std::vector<Vertex> vertices;
extern std::vector<Face> faces;
extern std::vector<Coordenada> coordenadas;
extern std::vector<Vertex> normals;

// Funções para criação das primitivas
void createBox(int half, int divisions);
void createPlane(float length, int divisions);
void createSphere(float radius, int slices, int stacks);
void createCone(float bottomRadius, float height, int slices, int stacks);
void createCylinder(float radius, float height, int slices);
void createTorus(float majorRadius, float minorRadius, int slices, int stacks);
void createBezierPatches(const std::vector<std::vector<int>>& patches, const std::vector<Vertex>& controlPoints, int tessellationLevel);

#endif // PRIMITIVES_H
