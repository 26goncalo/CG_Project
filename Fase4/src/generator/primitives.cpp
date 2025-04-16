#include "primitives.h"
#include <cmath>
#include <vector>

// Definição dos vetores globais
std::vector<Vertex> vertices;
std::vector<Face> faces;
std::vector<Coordenada> coordenadas;

// -----------------------------------BOX----------------------------------
void createBox(int half, int divisions)
{
    float step = (2.0f * half) / divisions;
    int offset = vertices.size();
    // FRONT FACE
    for (int j = 0; j <= divisions; ++j)
    {
        for (int i = 0; i <= divisions; ++i)
        {
            Vertex v;
            v.x = -half + i * step;
            v.y = -half + j * step;
            v.z = half;
            vertices.push_back(v);
            Coordenada uv = {(float)i / divisions, (float)j / divisions};  // u = i / divisions, v = j / divisions
            coordenadas.push_back(uv);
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

    // BACK FACE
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
            Coordenada uv = {1.0f - (float)i / divisions, (float)j / divisions};  // u = i / divisions, v = j / divisions
            coordenadas.push_back(uv);
        }
    }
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
            Coordenada uv = {(float)i / divisions, (float)j / divisions};  // u = i / divisions, v = j / divisions
            coordenadas.push_back(uv);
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
            Coordenada uv = {(float)i / divisions, (float)j / divisions};  // u = i / divisions, v = j / divisions
            coordenadas.push_back(uv);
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

    // TOP FACE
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
            Coordenada uv = {(float)i / divisions, (float)j / divisions};  // u = i / divisions, v = j / divisions
            coordenadas.push_back(uv);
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
            Coordenada uv = {(float)i / divisions, (float)j / divisions};  // u = i / divisions, v = j / divisions
            coordenadas.push_back(uv);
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
}

// -----------------------------------PLANE----------------------------------
void createPlane(float length, int divisions)
{
    float half = length / 2.0f;
    float step = length / divisions;

    for (int j = 0; j <= divisions; ++j)
    {
        for (int i = 0; i <= divisions; ++i)
        {
            Vertex v;
            v.x = -half + i * step;
            v.y = 0;
            v.z = half - j * step;
            vertices.push_back(v);
            Coordenada coord;
            coord.u = (float)i / divisions;  // Mapeia a coordenada x para [0, 1]
            coord.v = (float)j / divisions;  // Mapeia a coordenada z para [0, 1]
            coordenadas.push_back(coord);
        }
    }

    for (int j = 0; j < divisions; ++j)
    {
        for (int i = 0; i < divisions; ++i)
        {
            int v0 = j * (divisions + 1) + i;
            int v1 = j * (divisions + 1) + (i + 1);
            int v2 = (j + 1) * (divisions + 1) + (i + 1);
            int v3 = (j + 1) * (divisions + 1) + i;
            faces.push_back({v0, v1, v2, v3});
            // Face inferior (duplicando o triângulo)
            faces.push_back({v3, v2, v1, v0});
        }
    }
}

// -----------------------------------SPHERE----------------------------------
void createSphere(float radius, int slices, int stacks)
{
    int offset = vertices.size();
    float betaStep = M_PI / stacks;
    float alphaStep = 2.0f * M_PI / slices;

    for (int i = 0; i <= stacks; ++i)
    {
        float beta = -M_PI / 2 + i * betaStep;
        for (int j = 0; j <= slices; ++j)
        {
            float alpha = j * alphaStep;
            Vertex v;
            v.x = radius * cos(beta) * sin(alpha);
            v.y = radius * sin(beta);
            v.z = radius * cos(beta) * cos(alpha);
            vertices.push_back(v);
            Coordenada coord;
            coord.u = (float)j / slices;  // Mapeia o ângulo alpha para [0, 1]
            coord.v = (float)i / stacks;  // Mapeia o ângulo beta para [0, 1]
            coordenadas.push_back(coord);
        }
    }

    for (int i = 0; i < stacks; ++i)
    {
        for (int j = 0; j < slices; ++j)
        {
            int first = offset + i * (slices + 1) + j;
            int second = first + (slices + 1);
            faces.push_back({first, first + 1, second + 1, second});
        }
    }
}

// -----------------------------------CONE----------------------------------
void createCone(float bottomRadius, float height, int slices, int stacks)
{
    int offset;
    // LATERAL
    offset = vertices.size();
    for (int i = 0; i <= stacks; i++)
    {
        float t = (float)i / stacks;
        float r = bottomRadius * (1 - t);
        float y = height * t;
        for (int j = 0; j <= slices; j++)
        {
            float angle = j * 2.0f * M_PI / slices;
            Vertex v;
            v.x = r * sin(angle);
            v.y = y;
            v.z = r * cos(angle);
            vertices.push_back(v);
            Coordenada coord;
            coord.u = (float)j / slices;  // Mapeia o ângulo ao redor do cone
            coord.v = t;  // Mapeia a altura ao longo do cone
            coordenadas.push_back(coord);
        }
    }
    for (int i = 0; i < stacks; i++)
    {
        for (int j = 0; j < slices; j++)
        {
            int first = offset + i * (slices + 1) + j;
            int second = first + (slices + 1);
            faces.push_back({first, first + 1, second + 1, second});
        }
    }

    // BASE
    offset = vertices.size();
    Vertex center = {0, 0, 0};
    vertices.push_back(center);
    int centerIndex = offset;
    Coordenada centerCoord;
    centerCoord.u = 0.0f;  // Centro da base tem u = 0
    centerCoord.v = 0.0f;  // Centro da base tem v = 0
    coordenadas.push_back(centerCoord);
    for (int j = 0; j <= slices; j++)
    {
        float angle = j * 2.0f * M_PI / slices;
        Vertex v;
        v.x = bottomRadius * cos(angle);
        v.y = 0;
        v.z = bottomRadius * sin(angle);
        vertices.push_back(v);
        Coordenada coord;
        coord.u = (float)j / slices;  // Mapeia o ângulo ao redor da base
        coord.v = 1.0f;  // Base tem coordenada v constante igual a 1
        coordenadas.push_back(coord);
    }
    for (int j = 0; j < slices; j++)
    {
        int p0 = centerIndex;
        int p1 = centerIndex + 1 + j;
        int p2 = centerIndex + 1 + ((j + 1) % (slices + 1));
        faces.push_back({p0, p1, p2, p2});
    }
}

// -----------------------------------CYLINDER----------------------------------
void createCylinder(float radius, float height, int slices)
{
    int offset;
    float halfHeight = height / 2.0f;
    float angle;

    // Superfície Lateral
    offset = vertices.size();
    for (int i = 0; i <= slices; i++)
    {
        angle = i * 2.0f * M_PI / slices;
        float x = radius * sin(angle);
        float z = radius * cos(angle);
        Vertex v;
        v.x = x;
        v.y = -halfHeight;
        v.z = z;
        vertices.push_back(v);
        v.y = halfHeight;
        vertices.push_back(v);
        Coordenada coord;
        coord.u = (float)i / slices;  // mapeia o ângulo ao longo da circunferência
        coord.v = 0.0f;  // Coordenada UV da base (não alteramos a altura aqui)
        coordenadas.push_back(coord);
        coord.v = 1.0f;  // Coordenada UV para o topo
        coordenadas.push_back(coord);
    }
    for (int i = 0; i < slices; i++)
    {
        int v0 = offset + 2 * i;
        int v1 = offset + 2 * (i + 1);
        int v2 = offset + 2 * (i + 1) + 1;
        int v3 = offset + 2 * i + 1;
        faces.push_back({v0, v1, v2, v3});
    }

    // Disco Superior
    offset = vertices.size();
    Vertex topCenter = {0, halfHeight, 0};
    vertices.push_back(topCenter);
    int topCenterIndex = offset;
    Coordenada centerCoord;
    centerCoord.u = 0.5f;  // O centro da base terá u = 0.5
    centerCoord.v = 0.5f;  // O centro da base terá v = 0.5
    coordenadas.push_back(centerCoord);
    for (int i = 0; i <= slices; i++)
    {
        angle = i * 2.0f * M_PI / slices;
        Vertex v;
        v.x = radius * sin(angle);
        v.y = halfHeight;
        v.z = radius * cos(angle);
        vertices.push_back(v);
        Coordenada coord;
        coord.u = (float)i / slices;  // Mapeia o ângulo ao redor do topo
        coord.v = 0.0f;
        coordenadas.push_back(coord);
    }
    for (int i = 0; i < slices; i++)
    {
        int v1 = topCenterIndex + 1 + i;
        int v2 = topCenterIndex + 1 + i + 1;
        faces.push_back({topCenterIndex, v1, v2, v2});
    }

    // Disco Inferior
    offset = vertices.size();
    Vertex bottomCenter = {0, -halfHeight, 0};
    vertices.push_back(bottomCenter);
    int bottomCenterIndex = offset;
    Coordenada bottomCenterCoord;
    bottomCenterCoord.u = 0.5f;  // O centro da base terá u = 0.5
    bottomCenterCoord.v = 0.5f;  // O centro da base terá v = 0.5
    coordenadas.push_back(bottomCenterCoord);
    for (int i = 0; i <= slices; i++)
    {
        angle = i * 2.0f * M_PI / slices;
        Vertex v;
        v.x = radius * sin(angle);
        v.y = -halfHeight;
        v.z = radius * cos(angle);
        vertices.push_back(v);
        Coordenada coord;
        coord.u = (float)i / slices;  // Mapeia o ângulo ao redor da base
        coord.v = 0.0f; 
        coordenadas.push_back(coord);
    }
    for (int i = 0; i < slices; i++)
    {
        int v1 = bottomCenterIndex + 1 + i;
        int v2 = bottomCenterIndex + 1 + i + 1;
        faces.push_back({bottomCenterIndex, v2, v1, v1});
    }
}

// -----------------------------------TORUS----------------------------------
void createTorus(float majorRadius, float minorRadius, int slices, int stacks)
{
    int offset = vertices.size();
    float betaStep = 2.0f * M_PI / stacks;
    float alphaStep = 2.0f * M_PI / slices;
    // Cria os vértices do torus
    for (int i = 0; i <= stacks; ++i)
    {
        float beta = i * betaStep; // ângulo para o "tubo"
        for (int j = 0; j <= slices; ++j)
        {
            float alpha = j * alphaStep; // ângulo para o círculo principal
            Vertex v;
            v.x = (majorRadius + minorRadius * cos(beta)) * cos(alpha);
            v.y = (majorRadius + minorRadius * cos(beta)) * sin(alpha);
            v.z = minorRadius * sin(beta);
            vertices.push_back(v);
            Coordenada coord;
            coord.u = (float)j / slices; // ao longo da circunferência exterior
            coord.v = (float)i / stacks; // ao longo da secção circular interior
            coordenadas.push_back(coord);
        }
    }

    // Cria as faces
    for (int i = 0; i < stacks; ++i)
    {
        for (int j = 0; j < slices; ++j)
        {
            int first = offset + i * (slices + 1) + j;
            int second = first + (slices + 1);
            faces.push_back({first, first + 1, second + 1, second});
        }
    }
}

// --------------------------------BEZIER_CURVES-------------------------------
// Função para calcular o ponto da curva de Bézier de grau 3 (cúbica)
// O 'i' 0, 1, 2, 3 corresponde a P0, P1, P2, P3
// Fórmula do polinómio de Bernstein
float bernstein(int i, float t)
{
    switch (i)
    {
    case 0:
        return (1 - t) * (1 - t) * (1 - t);
    case 1:
        return 3 * t * (1 - t) * (1 - t);
    case 2:
        return 3 * t * t * (1 - t);
    case 3:
        return t * t * t;
    }
    return 0;
}

// Calcula um ponto num patch de Bézier 4x4
Vertex computeBezierPoint(std::vector<Vertex> controlPoints, float u, float v)
{
    Vertex point = {0, 0, 0};
    for (int i = 0; i < 4; ++i)
    {
        float bu = bernstein(i, u);
        for (int j = 0; j < 4; ++j)
        {
            float bv = bernstein(j, v);
            Vertex cp = controlPoints[i * 4 + j];
            point.x += bu * bv * cp.x;
            point.y += bu * bv * cp.y;
            point.z += bu * bv * cp.z;
        }
    }
    return point;
}

void createBezierPatches(const std::vector<std::vector<int>>& patches, const std::vector<Vertex>& controlPoints, int tessellationLevel)
{
    int offset = vertices.size();

    for (const auto& patch : patches) {
        // Obter os 16 pontos de controlo do patch
        std::vector<Vertex> patchPoints(16);
        for (int i = 0; i < 16; ++i) {
            patchPoints[i] = controlPoints[patch[i]];
        }

        // Gerar pontos
        for (int i = 0; i <= tessellationLevel; ++i) {
            float u = (float)i / tessellationLevel;
            for (int j = 0; j <= tessellationLevel; ++j) {
                float v = (float)j / tessellationLevel;
                Vertex p = computeBezierPoint(patchPoints, u, v);
                vertices.push_back(p);
                Coordenada uv;
                uv.u = u;
                uv.v = v;
                coordenadas.push_back(uv);
            }
        }

        // Gerar faces
        for (int i = 0; i < tessellationLevel; ++i) {
            for (int j = 0; j < tessellationLevel; ++j) {
                int rowSize = tessellationLevel + 1;
                int idx0 = offset + i * rowSize + j;
                int idx1 = idx0 + 1;
                int idx2 = idx0 + rowSize;
                int idx3 = idx2 + 1;
                faces.push_back({idx0, idx1, idx3, idx2});
            }
        }

        offset += (tessellationLevel + 1) * (tessellationLevel + 1);
    }
}