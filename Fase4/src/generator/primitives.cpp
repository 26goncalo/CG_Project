#include "primitives.h"
#include <cmath>
#include <vector>

// Definição dos vetores globais
std::vector<Vertex> vertices;
std::vector<Face> faces;
std::vector<Coordenada> coordenadas;
std::vector<Vertex> normals;

Vertex normalize(const Vertex &v)
{
    float length = sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (length != 0.0f)
    {
        return {v.x / length, v.y / length, v.z / length};
    }else{
        return {0.0, 0.0, 0.0};
    }
}

// -----------------------------------BOX----------------------------------
void createBox(int halfInt, int divisions)
{
    float half = (float)halfInt;
    float step = (2.0f * half) / divisions;

    // 1) FRONT FACE (normal = +Z)
    {
        int offset = vertices.size();
        for (int j = 0; j <= divisions; ++j) {
            for (int i = 0; i <= divisions; ++i) {
                Vertex v = {
                    -half + i * step,
                    -half + j * step,
                     half
                };
                vertices.push_back(v);
                normals.push_back(normalize({0.0f, 0.0f, 1.0f}));
                coordenadas.push_back({ (float)i / divisions, (float)j / divisions });
            }
        }
        for (int j = 0; j < divisions; ++j) {
            for (int i = 0; i < divisions; ++i) {
                int v0 = offset + j * (divisions + 1) + i;
                int v1 = offset + j * (divisions + 1) + (i + 1);
                int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
                int v3 = offset + (j + 1) * (divisions + 1) + i;
                faces.push_back({ v0, v1, v2, v3 });
            }
        }
    }

    // 2) BACK FACE (normal = -Z)
    {
        int offset = vertices.size();
        for (int j = 0; j <= divisions; ++j) {
            for (int i = 0; i <= divisions; ++i) {
                Vertex v = {
                    -half + i * step,
                    -half + j * step,
                    -half
                };
                vertices.push_back(v);
                normals.push_back(normalize({0.0f, 0.0f, -1.0f}));
                coordenadas.push_back({ 1.0f - (float)i / divisions, (float)j / divisions });
            }
        }
        for (int j = 0; j < divisions; ++j) {
            for (int i = 0; i < divisions; ++i) {
                int v0 = offset + j * (divisions + 1) + i;
                int v1 = offset + (j + 1) * (divisions + 1) + i;
                int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
                int v3 = offset + j * (divisions + 1) + (i + 1);
                faces.push_back({ v0, v1, v2, v3 });
            }
        }
    }

    // 3) RIGHT FACE (normal = +X)
    {
        int offset = vertices.size();
        for (int j = 0; j <= divisions; ++j) {
            for (int i = 0; i <= divisions; ++i) {
                Vertex v = {
                     half,
                    -half + j * step,
                     half - i * step
                };
                vertices.push_back(v);
                normals.push_back(normalize({1.0f, 0.0f, 0.0f}));
                coordenadas.push_back({ (float)i / divisions, (float)j / divisions });
            }
        }
        for (int j = 0; j < divisions; ++j) {
            for (int i = 0; i < divisions; ++i) {
                int v0 = offset + j * (divisions + 1) + i;
                int v1 = offset + j * (divisions + 1) + (i + 1);
                int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
                int v3 = offset + (j + 1) * (divisions + 1) + i;
                faces.push_back({ v0, v1, v2, v3 });
            }
        }
    }

    // 4) LEFT FACE (normal = -X)
    {
        int offset = vertices.size();
        for (int j = 0; j <= divisions; ++j) {
            for (int i = 0; i <= divisions; ++i) {
                Vertex v = {
                    -half,
                    -half + j * step,
                    -half + i * step
                };
                vertices.push_back(v);
                normals.push_back(normalize({-1.0f, 0.0f, 0.0f}));
                coordenadas.push_back({ (float)i / divisions, (float)j / divisions });
            }
        }
        for (int j = 0; j < divisions; ++j) {
            for (int i = 0; i < divisions; ++i) {
                int v0 = offset + j * (divisions + 1) + i;
                int v1 = offset + j * (divisions + 1) + (i + 1);
                int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
                int v3 = offset + (j + 1) * (divisions + 1) + i;
                faces.push_back({ v0, v1, v2, v3 });
            }
        }
    }

    // 5) TOP FACE (normal = +Y)
    {
        int offset = vertices.size();
        for (int j = 0; j <= divisions; ++j) {
            for (int i = 0; i <= divisions; ++i) {
                Vertex v = {
                    -half + i * step,
                     half,
                     half - j * step
                };
                vertices.push_back(v);
                normals.push_back(normalize({0.0f, 1.0f, 0.0f}));
                coordenadas.push_back({ (float)i / divisions, (float)j / divisions });
            }
        }
        for (int j = 0; j < divisions; ++j) {
            for (int i = 0; i < divisions; ++i) {
                int v0 = offset + j * (divisions + 1) + i;
                int v1 = offset + j * (divisions + 1) + (i + 1);
                int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
                int v3 = offset + (j + 1) * (divisions + 1) + i;
                faces.push_back({ v3, v0, v1, v2 });
            }
        }
    }

    // 6) BOTTOM FACE (normal = -Y)
    {
        int offset = vertices.size();
        for (int j = 0; j <= divisions; ++j) {
            for (int i = 0; i <= divisions; ++i) {
                Vertex v = {
                    -half + i * step,
                    -half,
                    -half + j * step
                };
                vertices.push_back(v);
                normals.push_back(normalize({0.0f, -1.0f, 0.0f}));
                coordenadas.push_back({ (float)i / divisions, (float)j / divisions });
            }
        }
        for (int j = 0; j < divisions; ++j) {
            for (int i = 0; i < divisions; ++i) {
                int v0 = offset + j * (divisions + 1) + i;
                int v1 = offset + j * (divisions + 1) + (i + 1);
                int v2 = offset + (j + 1) * (divisions + 1) + (i + 1);
                int v3 = offset + (j + 1) * (divisions + 1) + i;
                faces.push_back({ v0, v1, v2, v3 });
            }
        }
    }
}

// -----------------------------------PLANE----------------------------------
void createPlane(float length, int divisions)
{
    float half = length / 2.0f;
    float step = length / divisions;

    // Offset inicial no array de vértices
    int offset = vertices.size();

    // 1) Gerar vértices, normais e UVs
    for (int j = 0; j <= divisions; ++j) {
        for (int i = 0; i <= divisions; ++i) {
            Vertex v;
            v.x = -half + i * step;
            v.y = 0.0f;
            v.z =  half - j * step;

            // Coordenada UV
            Coordenada uv;
            uv.u = (float)i / divisions;
            uv.v = (float)j / divisions;

            //Vértice da face superior
            vertices.push_back(v);
            normals.push_back(normalize({0.0f, 1.0f, 0.0f}));
            coordenadas.push_back(uv);

            //Vértice da face inferior
            vertices.push_back(v);
            normals.push_back(normalize({0.0f, -1.0f, 0.0f}));
            coordenadas.push_back(uv);
        }
    }

    // 2) Gerar faces, tanto superior como inferior
    for (int j = 0; j < divisions; ++j) {
        for (int i = 0; i < divisions; ++i) {
            // Índice do vértice inicial no grid
            int idx = j * (divisions + 1) + i;
            // Cada vértice foi duplicado, logo cada idx ocupa duas posições consecutivas
            int base = offset + idx * 2;

            // Índices dos quatro vértices da face superior
            int v0 = base;
            int v1 = base + 2;
            int v2 = base + 2 + (divisions + 1) * 2;
            int v3 = base +     (divisions + 1) * 2;

            // Face superior
            faces.push_back({ v0, v1, v2, v3 });

            // Índices correspondentes na face inferior (cada +1)
            int w0 = v0 + 1;
            int w1 = v1 + 1;
            int w2 = v2 + 1;
            int w3 = v3 + 1;

            // Face inferior
            faces.push_back({ w0, w3, w2, w1 });
        }
    }
}

// -----------------------------------SPHERE----------------------------------
void createSphere(float radius, int slices, int stacks)
{
    float betaStep = M_PI / stacks;
    float alphaStep = 2.0f * M_PI / slices;

    for (int i = 0; i < stacks; ++i)
    {
        float beta = -M_PI / 2 + i * betaStep;
        float nextBeta = beta + betaStep;

        for (int j = 0; j < slices; ++j)
        {
            float alpha = j * alphaStep;
            float nextAlpha = alpha + alphaStep;

            // Vértice 0
            Vertex v0 = {
                (float)(radius * cos(beta) * sin(alpha)),
                (float)(radius * sin(beta)),
                (float)(radius * cos(beta) * cos(alpha))};
            vertices.push_back(v0);
            normals.push_back(normalize(v0));
            coordenadas.push_back({(float)j / slices, (float)i / stacks});

            // Vértice 1
            Vertex v1 = {
                (float)(radius * cos(beta) * sin(nextAlpha)),
                (float)(radius * sin(beta)),
                (float)(radius * cos(beta) * cos(nextAlpha))};
            vertices.push_back(v1);
            normals.push_back(normalize(v1));
            coordenadas.push_back({(float)(j + 1) / slices, (float)i / stacks});

            // Vértice 2
            Vertex v2 = {
                (float)(radius * cos(nextBeta) * sin(nextAlpha)),
                (float)(radius * sin(nextBeta)),
                (float)(radius * cos(nextBeta) * cos(nextAlpha))};
            vertices.push_back(v2);
            normals.push_back(normalize(v2));
            coordenadas.push_back({(float)(j + 1) / slices, (float)(i + 1) / stacks});

            // Vértice 3
            Vertex v3 = {
                (float)(radius * cos(nextBeta) * sin(alpha)),
                (float)(radius * sin(nextBeta)),
                (float)(radius * cos(nextBeta) * cos(alpha))};
            vertices.push_back(v3);
            normals.push_back(normalize(v3));
            coordenadas.push_back({(float)j / slices, (float)(i + 1) / stacks});

            int base = vertices.size() - 4;
            faces.push_back({base + 3, base, base + 1, base + 2});
        }
    }
}


// -----------------------------------CONE----------------------------------
void createCone(float bottomRadius, float height, int slices, int stacks)
{
    // LATERAL
    int offset = vertices.size();
    for (int i = 0; i <= stacks; i++)
    {
        float t = (float)i / stacks;
        float r = bottomRadius * (1 - t);
        float y = height * t;

        for (int j = 0; j <= slices; j++)
        {
            float angle = j * 2.0f * M_PI / slices;
            float x = r * sin(angle);
            float z = r * cos(angle);

            Vertex pos = {x, y, z};
            vertices.push_back(pos);

            // Normal da lateral
            if(i==stacks){ // Topo
                normals.push_back({0.0f, 1.0f, 0.0f});
            }else{
                float nx = sin(angle);
                float ny = bottomRadius / height;
                float nz = cos(angle);
                normals.push_back(normalize({nx, ny, nz}));
            }

            Coordenada coord;
            coord.u = (float)j / slices;
            coord.v = t;
            coordenadas.push_back(coord);
        }
    }

    for (int i = 0; i < stacks; i++)
    {
        for (int j = 0; j < slices; j++)
        {
            int first = offset + i * (slices + 1) + j;
            int second = first + (slices + 1);
            faces.push_back({first + 1, second + 1, second, first});

        }
    }
    

    // BASE
    offset = vertices.size();
    Vertex center = {0, 0, 0};
    vertices.push_back(center);
    normals.push_back({0, -1, 0}); // Normal da base
    coordenadas.push_back({0.5f, 0.5f}); // Centro UV da base

    for (int j = 0; j <= slices; j++)
    {
        float angle = j * 2.0f * M_PI / slices;
        float x = bottomRadius * cos(angle);
        float z = bottomRadius * sin(angle);
        Vertex v = {x, 0, z};
        vertices.push_back(v);
        normals.push_back({0, -1, 0}); // Normal para baixo

        Coordenada coord;
        coord.u = (x / (2 * bottomRadius)) + 0.5f;
        coord.v = (z / (2 * bottomRadius)) + 0.5f;
        coordenadas.push_back(coord);
    }

    for (int j = 0; j < slices; j++)
    {
        int p0 = offset;
        int p1 = offset + 1 + j;
        int p2 = offset + 1 + ((j + 1) % (slices + 1));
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

        // Vértice para a face lateral (em baixo)
        Vertex v;
        v.x = x;
        v.y = -halfHeight;
        v.z = z;
        vertices.push_back(v);

        // Normal da face lateral (direção do vetor normal)
        Vertex normal;
        normal.x = x;
        normal.y = 0.0f;
        normal.z = z;
        normals.push_back(normal);

        // Vértice para a face lateral (em cima)
        v.y = halfHeight;
        vertices.push_back(v);

        // Normal da face lateral
        normals.push_back(normal);

        // Coordenada de textura
        Coordenada coord;
        coord.u = (float)i / slices;  // Mapeia o ângulo ao longo da circunferência
        coord.v = 0.0f;  // Coordenada UV da base
        coordenadas.push_back(coord);
        coord.v = 1.0f;  // Coordenada UV para o topo
        coordenadas.push_back(coord);
    }

    // Faces laterais (quadrados)
    for (int i = 0; i < slices; i++)
    {
        int v0 = offset + 2 * i;
        int v1 = offset + 2 * (i + 1);
        int v2 = offset + 2 * (i + 1) + 1;
        int v3 = offset + 2 * i + 1;
        faces.push_back({v0, v1, v2, v3});
    }

    // Base Superior
    offset = vertices.size();
    Vertex topCenter = {0, halfHeight, 0};
    vertices.push_back(topCenter);
    int topCenterIndex = offset;

    // Normal do topo
    Vertex topNormal = {0.0f, 1.0f, 0.0f};
    normals.push_back(topNormal);

    Coordenada centerCoord;
    centerCoord.u = 0.5f;  // O centro da base terá u = 0.5
    centerCoord.v = 0.5f;  // O centro da base terá v = 0.5
    coordenadas.push_back(centerCoord);

    // Vértices do topo
    for (int i = 0; i <= slices; i++)
    {
        angle = i * 2.0f * M_PI / slices;
        Vertex v;
        v.x = radius * sin(angle);
        v.y = halfHeight;
        v.z = radius * cos(angle);
        vertices.push_back(v);

        // Normal do topo (sempre (0, 1, 0))
        normals.push_back(topNormal);

        Coordenada coord;
        coord.u = 0.5f - 0.5f * sin(angle);
        coord.v = 0.5f + 0.5f * cos(angle);
        coordenadas.push_back(coord);
    }

    // Faces do topo (usando 4 vértices)
    for (int i = 0; i < slices; i++)
    {
        int v0 = topCenterIndex;
        int v1 = topCenterIndex + 1 + i;
        int v2 = topCenterIndex + 1 + ((i + 1) % slices);
        int v3 = topCenterIndex + 1 + ((i + 1) % slices);
        faces.push_back({v0, v1, v2, v3});
    }

    // Base Inferior
    offset = vertices.size();
    Vertex bottomCenter = {0, -halfHeight, 0};
    vertices.push_back(bottomCenter);
    int bottomCenterIndex = offset;

    // Normal do fundo
    Vertex bottomNormal = {0.0f, -1.0f, 0.0f};
    normals.push_back(bottomNormal);

    Coordenada bottomCenterCoord;
    bottomCenterCoord.u = 0.5f;
    bottomCenterCoord.v = 0.5f;
    coordenadas.push_back(bottomCenterCoord);

    // Vértices do fundo
    for (int i = 0; i <= slices; i++)
    {
        angle = i * 2.0f * M_PI / slices;
        Vertex v;
        v.x = radius * sin(angle);
        v.y = -halfHeight;
        v.z = radius * cos(angle);
        vertices.push_back(v);

        // Normal do fundo (sempre (0, -1, 0))
        normals.push_back(bottomNormal);

        Coordenada coord;
        coord.u = 0.5f + 0.5f * sin(angle);
        coord.v = 0.5f + 0.5f * cos(angle);
        coordenadas.push_back(coord);
    }

    // Faces do fundo (usando 4 vértices)
    for (int i = 0; i < slices; i++)
    {
        int v0 = bottomCenterIndex;
        int v1 = bottomCenterIndex + 1 + i;
        int v2 = bottomCenterIndex + 1 + ((i + 1) % slices);
        int v3 = bottomCenterIndex + 1 + ((i + 1) % slices);
        faces.push_back({v0, v3, v2, v1});
    }
}



// -----------------------------------TORUS----------------------------------
void createTorus(float majorRadius, float minorRadius, int slices, int stacks)
{
    int offset = vertices.size();
    float betaStep  = 2.0f * M_PI / stacks;
    float alphaStep = 2.0f * M_PI / slices;

    // 1) VERTICES + NORMALS + UVs
    for (int i = 0; i <= stacks; ++i) {
        float beta = i * betaStep;
        float cosB = cos(beta), sinB = sin(beta);

        for (int j = 0; j <= slices; ++j) {
            float alpha = j * alphaStep;
            float cosA = cos(alpha), sinA = sin(alpha);

            // Posição do vértice
            Vertex p;
            p.x = (majorRadius + minorRadius * cosB) * cosA;
            p.y = (majorRadius + minorRadius * cosB) * sinA;
            p.z = minorRadius * sinB;
            vertices.push_back(p);

            // Normal: vetor do centro do tubo até p
            Vertex centro = { majorRadius * cosA,
                              majorRadius * sinA,
                              0.0f };
            Vertex n = { p.x - centro.x,
                         p.y - centro.y,
                         p.z - centro.z };
            normals.push_back(normalize(n));

            // Coordenadas UV
            Coordenada uv;
            uv.v = (float)j / slices;
            uv.u = (float)i / stacks;
            coordenadas.push_back(uv);
        }
    }

    // 2) FACES rodando sobre stacks e slices
    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < slices; ++j) {
            int first  = offset + i     * (slices + 1) + j;
            int second = offset + (i+1) * (slices + 1) + j;
            faces.push_back({
                first,
                first  + 1,
                second + 1,
                second
            });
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

float bernsteinDerivative(int i, float t)
{
    switch(i)
    {
        case 0: 
            return -3 * (1 - t) * (1 - t);      
        case 1: 
            return  3 * (3 * t * t - 4 * t + 1);
        case 2: 
            return  3 * (-3 * t * t + 2 * t);
        case 3: 
            return  3 * t * t;
        default: 
            return 0.0f;
    }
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

Vertex computeBezierNormal(std::vector<Vertex> controlPoints, float u, float v)
{
    Vertex du = {0, 0, 0};
    Vertex dv = {0, 0, 0};

    for (int i = 0; i < 4; ++i)
    {
        float bu = bernstein(i, u);
        float dbu = bernsteinDerivative(i, u);

        for (int j = 0; j < 4; ++j)
        {
            float bv = bernstein(j, v);
            float dbv = bernsteinDerivative(j, v);
            Vertex cp = controlPoints[i * 4 + j];

            // Derivada em u
            du.x += dbu * bv * cp.x;
            du.y += dbu * bv * cp.y;
            du.z += dbu * bv * cp.z;

            // Derivada em v
            dv.x += bu * dbv * cp.x;
            dv.y += bu * dbv * cp.y;
            dv.z += bu * dbv * cp.z;
        }
    }

    // Produto vetorial
    Vertex normal;
    normal.x = dv.y * du.z - dv.z * du.y;
    normal.y = dv.z * du.x - dv.x * du.z;
    normal.z = dv.x * du.y - dv.y * du.x;

    return normalize(normal);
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
                Vertex n = computeBezierNormal(patchPoints, u, v);
                normals.push_back(n);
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
                faces.push_back({idx2, idx0, idx1, idx3});
            }
        }

        offset += (tessellationLevel + 1) * (tessellationLevel + 1);
    }
}