#include "model.h"
#include "new_translation_rotation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <GL/glut.h>
#include <math.h>

#ifdef __cplusplus
#include <vector>
#include <string>
using namespace std;
#endif

// Vetores globais para armazenar os nomes dos modelos e os dados do VBO
#ifdef __cplusplus
//  Vetor global para armazenar os modelos com as suas transformações
vector<ModelData> globalModelData;
vector<GLuint> modelVBOs;
vector<GLuint> normalVBOs;
vector<int> modelVertexCounts;
vector<GLuint> modelVBOsCurves;
vector<int> modelVertexCountsCurves;
#endif

typedef struct
{
    float x, y, z;
} Vertex3d;

void initModelData(ModelData *model)
{
    model->vertices = NULL;
    model->normais = NULL;
    model->floatCount = 0;
    model->capacity = 0;
}

Vertex3d computeNormal(Vertex3d v1, Vertex3d v2, Vertex3d v3)
{
    Vertex3d u = {v2.x - v1.x, v2.y - v1.y, v2.z - v1.z};
    Vertex3d v = {v3.x - v1.x, v3.y - v1.y, v3.z - v1.z};
    Vertex3d normal;
    normal.x = u.y * v.z - u.z * v.y;
    normal.y = u.z * v.x - u.x * v.z;
    normal.z = u.x * v.y - u.y * v.x;
    // Normaliza
    float length = sqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    if (length != 0.0f)
    {
        normal.x /= length;
        normal.y /= length;
        normal.z /= length;
    }
    return normal;
}

void addModelVertexAndNormal(ModelData *model, float vx, float vy, float vz,
                             float nx, float ny, float nz)
{
    // Realocar se necessário
    if (model->floatCount + 3 > model->capacity)
    {
        if (model->capacity == 0)
            model->capacity = 256;
        else
            model->capacity *= 2;

        model->vertices = (float *)realloc(model->vertices, model->capacity * sizeof(float));
        model->normais = (float *)realloc(model->normais, model->capacity * sizeof(float));

        if (!model->vertices || !model->normais)
        {
            fprintf(stderr, "Erro ao realocar memória\n");
            exit(1);
        }
    }

    model->vertices[model->floatCount] = vx;
    model->normais[model->floatCount] = nx;
    model->floatCount++;

    model->vertices[model->floatCount] = vy;
    model->normais[model->floatCount] = ny;
    model->floatCount++;

    model->vertices[model->floatCount] = vz;
    model->normais[model->floatCount] = nz;
    model->floatCount++;
}

void readModelFromFile(ModelData *modelData)
{
    char filePath[512];
    sprintf(filePath, "../../../models/%s", modelData->modelFile);
    FILE *f = fopen(filePath, "r");
    if (!f)
    {
        fprintf(stderr, "Não foi possível abrir o arquivo %s\n", modelData->modelFile);
        exit(1);
    }

    Vertex3d *fileVertices = NULL;
    int vertexCount = 0, vertexCapacity = 0;

    char line[256];
    while (fgets(line, sizeof(line), f))
    {
        if (line[0] == '#')
            continue;
        if (line[0] == 'v')
        {
            float x, y, z;
            if (sscanf(line, "v %f %f %f", &x, &y, &z) == 3)
            {
                if (vertexCount >= vertexCapacity)
                {
                    if (vertexCapacity == 0)
                        vertexCapacity = 128;
                    else
                        vertexCapacity *= 2;
                    fileVertices = (Vertex3d *)realloc(fileVertices, vertexCapacity * sizeof(Vertex3d));
                    if (!fileVertices)
                    {
                        fprintf(stderr, "Erro ao alocar memória\n");
                        exit(1);
                    }
                }
                fileVertices[vertexCount].x = x;
                fileVertices[vertexCount].y = y;
                fileVertices[vertexCount].z = z;
                vertexCount++;
            }
        }
        else if (line[0] == 'f')
        {
            char *token = strtok(line, " \t\n");
            int indices[64];
            int count = 0;
            while ((token = strtok(NULL, " \t\n")) != NULL)
                indices[count++] = atoi(token);
            if (count < 4)
                continue;
            if (count == 4)
            {
                // Triangulação para quadriláteros
                Vertex3d n1 = computeNormal(
                    fileVertices[indices[0]],
                    fileVertices[indices[1]],
                    fileVertices[indices[2]]);
                addModelVertexAndNormal(modelData, fileVertices[indices[0]].x, fileVertices[indices[0]].y, fileVertices[indices[0]].z, n1.x, n1.y, n1.z);
                addModelVertexAndNormal(modelData, fileVertices[indices[1]].x, fileVertices[indices[1]].y, fileVertices[indices[1]].z, n1.x, n1.y, n1.z);
                addModelVertexAndNormal(modelData, fileVertices[indices[2]].x, fileVertices[indices[2]].y, fileVertices[indices[2]].z, n1.x, n1.y, n1.z);
                

                Vertex3d n2 = computeNormal(
                    fileVertices[indices[0]],
                    fileVertices[indices[2]],
                    fileVertices[indices[3]]);
                addModelVertexAndNormal(modelData, fileVertices[indices[0]].x, fileVertices[indices[0]].y, fileVertices[indices[0]].z, n2.x, n2.y, n2.z);
                addModelVertexAndNormal(modelData, fileVertices[indices[2]].x, fileVertices[indices[2]].y, fileVertices[indices[2]].z, n2.x, n2.y, n2.z);
                addModelVertexAndNormal(modelData, fileVertices[indices[3]].x, fileVertices[indices[3]].y, fileVertices[indices[3]].z, n2.x, n2.y, n2.z);
            }
        }
    }
    fclose(f);
    free(fileVertices);
}

GLuint createModelVBO(ModelData modelData, int *vertexCountOut)
{
    GLuint vbo;
    int vertexCount = modelData.floatCount / 3;
    *vertexCountOut = vertexCount;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, modelData.floatCount * sizeof(float), modelData.vertices, GL_STATIC_DRAW);
    free(modelData.vertices);
    return vbo;
}

GLuint createNormalsVBO(ModelData modelData)
{
    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, modelData.floatCount * sizeof(float), modelData.normais, GL_STATIC_DRAW);
    free(modelData.normais);
    return vbo;
}

void loadModel(ModelData *model)
{
    readModelFromFile(model);
    int vertexCount;
    GLuint vbo = createModelVBO(*model, &vertexCount);
    modelVBOs.push_back(vbo);
    modelVertexCounts.push_back(vertexCount);
    GLuint normalsVbo = createNormalsVBO(*model);
    normalVBOs.push_back(normalsVbo);
    int animTIdx = 0, numPoints = 100;
    for (animTIdx = 0; animTIdx < model->transform.animated_translations.count; animTIdx++)
    {
        GLuint curvesVbo = createCatmullVBO(&model->transform.animated_translations, animTIdx, numPoints);
        modelVBOsCurves.push_back(curvesVbo);
        modelVertexCountsCurves.push_back(numPoints);
    }
}

void addModelFile(const char *filename, Transform transform, TransformType transformOrder[MAX_TRANSFORMS], int transformOrderCount, float diffuse[3], float ambient[3], float specular[3], float emissive[3], float shininess, const char *textureFile)
{
    ModelData md;
    initModelData(&md);
    strncpy(md.modelFile, filename, 255);
    md.modelFile[255] = '\0';
    md.transform = transform;
    md.transformOrderCount = transformOrderCount;
    for (int i = 0; i < transformOrderCount; i++)
    {
        md.transformOrder[i] = transformOrder[i];
    }
    for (int i = 0; i < 4; i++)
    {
        md.diffuse[i] = diffuse[i];
        md.ambient[i] = ambient[i];
        md.specular[i] = specular[i];
        md.emissive[i] = emissive[i];
    }
    md.shininess = shininess;
    strncpy(md.textureFile, textureFile, 255);
    md.textureFile[255] = '\0';
    globalModelData.push_back(md);
}

// Função para construir um array de vértices da curva e criar um VBO
GLuint createCatmullVBO(TranslationAnimated *ta, int idx, int npoints)
{
    std::vector<float> vertices(npoints * 3); // Cada ponto tem 3 floats (x,y,z)
    float pos[3], deriv[3];

    // Calcula os pontos da curva e guarda no vetor
    for (int i = 0; i < npoints; i++)
    {
        float gt = float(i) / float(npoints);
        getGlobalCatmullRomPoint(gt, ta->numPoints[idx], ta->points[idx], pos, deriv);
        vertices[i * 3 + 0] = pos[0];
        vertices[i * 3 + 1] = pos[1];
        vertices[i * 3 + 2] = pos[2];
    }

    // Cria o VBO e carrega os vértices
    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    return vbo;
}