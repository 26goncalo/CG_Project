#include "model.h"
#include "new_translation_rotation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <GL/glut.h>
#include <math.h>
#include <IL/il.h>

#ifdef __cplusplus
#include <vector>
#include <string>
using namespace std;
#endif
#include <cfloat>

// Vetores globais para armazenar os nomes dos modelos e os dados do VBO
#ifdef __cplusplus
vector<ModelData> globalModelData;
vector<GLuint> modelVBOs;
vector<GLuint> normalVBOs;
vector<GLuint> textureVBOs;
vector<int> modelVertexCounts;
vector<GLuint> modelVBOsCurves;
vector<int> modelVertexCountsCurves;
#endif

typedef struct
{
    float x, y, z;
} Vertex3d;

typedef struct
{
    float u, v;
} Vertex2d;

void initModelData(ModelData *model)
{
    model->vertices = NULL;
    model->normais = NULL;
    model->floatCount = 0;
    model->coordenadasCount = 0;
    model->capacity = 0;
}

void addModelVertexAndNormal(ModelData *model, float vx, float vy, float vz,
                             float nx, float ny, float nz,
                             float u, float v)
{
    // Realocar se necessário
    if (model->floatCount + 3 > model->capacity) {
        if (model->capacity == 0)
            model->capacity = 256;
        else
            model->capacity *= 2;
        float *newVertices = (float *)realloc(model->vertices, model->capacity * sizeof(float));
        float *newNormais = (float *)realloc(model->normais, model->capacity * sizeof(float));
        int texCapacity = (model->capacity / 3) * 2;
        float *newTexturas = (float *)realloc(model->texturas, texCapacity * sizeof(float));
        if (!newVertices || !newNormais || !newTexturas) {
            fprintf(stderr, "Erro ao realocar memória\n");
            exit(1);
        }
        model->vertices = newVertices;
        model->normais = newNormais;
        model->texturas = newTexturas;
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

    model->texturas[model->coordenadasCount] = u;
    model->coordenadasCount++;
    model->texturas[model->coordenadasCount] = v;
    model->coordenadasCount++;
}

void readModelFromFile(ModelData *modelData)
{
    char filePath[512];
    sprintf(filePath, "../../../models/%s", modelData->modelFile);
    FILE *f = fopen(filePath, "r");
    if (!f)
    {
        fprintf(stderr, "Não foi possível abrir o ficheiro %s\n", modelData->modelFile);
        exit(1);
    }

    Vertex3d *fileVertices = NULL;
    Vertex3d *fileNormals = NULL;
    Vertex2d *fileTexCoords = NULL;
    int vertexCount = 0, vertexCapacity = 0;
    int texCount = 0, texCapacity = 0;
    int normalsCount = 0;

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
                    fileNormals = (Vertex3d *)realloc(fileNormals, vertexCapacity * sizeof(Vertex3d));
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
        else if (line[0] == 'n')
        {
            float x, y, z;
            if (sscanf(line, "n %f %f %f", &x, &y, &z) == 3)
            {
                fileNormals[normalsCount].x = x;
                fileNormals[normalsCount].y = y;
                fileNormals[normalsCount].z = z;
                normalsCount++;
            }
        }
        else if (line[0] == 'c')
        {
            float u, v;
            if (sscanf(line, "c %f %f", &u, &v) == 2)
            {
                if (texCount >= texCapacity)
                {
                    texCapacity = texCapacity == 0 ? 128 : texCapacity * 2;
                    fileTexCoords = (Vertex2d *)realloc(fileTexCoords, texCapacity * sizeof(Vertex2d));
                    if (!fileTexCoords) { fprintf(stderr, "Erro ao alocar memória\n"); exit(1); }
                }
                fileTexCoords[texCount++] = (Vertex2d){u, v};
            }
        }
        else if (line[0] == 'f')
        {
            int idx[4];
            if (sscanf(line, "f %d %d %d %d", &idx[0], &idx[1], &idx[2], &idx[3]) == 4)
            {
                addModelVertexAndNormal(modelData,
                    fileVertices[idx[0]].x, fileVertices[idx[0]].y, fileVertices[idx[0]].z,
                    fileNormals[idx[0]].x, fileNormals[idx[0]].y, fileNormals[idx[0]].z,
                    fileTexCoords[idx[0]].u, fileTexCoords[idx[0]].v);
                addModelVertexAndNormal(modelData,
                    fileVertices[idx[1]].x, fileVertices[idx[1]].y, fileVertices[idx[1]].z,
                    fileNormals[idx[1]].x, fileNormals[idx[1]].y, fileNormals[idx[1]].z,
                    fileTexCoords[idx[1]].u, fileTexCoords[idx[1]].v);
                addModelVertexAndNormal(modelData,
                    fileVertices[idx[2]].x, fileVertices[idx[2]].y, fileVertices[idx[2]].z,
                    fileNormals[idx[2]].x, fileNormals[idx[2]].y, fileNormals[idx[2]].z,
                    fileTexCoords[idx[2]].u, fileTexCoords[idx[2]].v);

                addModelVertexAndNormal(modelData,
                    fileVertices[idx[0]].x, fileVertices[idx[0]].y, fileVertices[idx[0]].z,
                    fileNormals[idx[0]].x, fileNormals[idx[0]].y, fileNormals[idx[0]].z,
                    fileTexCoords[idx[0]].u, fileTexCoords[idx[0]].v);
                addModelVertexAndNormal(modelData,
                    fileVertices[idx[2]].x, fileVertices[idx[2]].y, fileVertices[idx[2]].z,
                    fileNormals[idx[2]].x, fileNormals[idx[2]].y, fileNormals[idx[2]].z,
                    fileTexCoords[idx[2]].u, fileTexCoords[idx[2]].v);
                addModelVertexAndNormal(modelData,
                    fileVertices[idx[3]].x, fileVertices[idx[3]].y, fileVertices[idx[3]].z,
                    fileNormals[idx[3]].x, fileNormals[idx[3]].y, fileNormals[idx[3]].z,
                    fileTexCoords[idx[3]].u, fileTexCoords[idx[3]].v);
            }
        }
    }
    fclose(f);
    free(fileVertices);
    free(fileNormals);
    free(fileTexCoords);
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

GLuint createTexturesVBO(ModelData modelData)
{
    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, modelData.coordenadasCount * sizeof(float), modelData.texturas, GL_STATIC_DRAW);
    free(modelData.texturas);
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
    GLuint texturesVbo = createTexturesVBO(*model);
    textureVBOs.push_back(texturesVbo);
    if (model->textureFile && strlen(model->textureFile) > 0) {
        loadTexture(model);
    }
    int animTIdx = 0, numPoints = 100;
    for (animTIdx = 0; animTIdx < model->transform.animated_translations.count; animTIdx++)
    {
        GLuint curvesVbo = createCatmullVBO(&model->transform.animated_translations, animTIdx, numPoints);
        modelVBOsCurves.push_back(curvesVbo);
        modelVertexCountsCurves.push_back(numPoints);
    }
}

void loadTexture(ModelData *model){
    unsigned int t;
    ilGenImages(1, &t);
    ilBindImage(t);
    if (ilLoadImage((ILstring)model->textureFile)) {
        ilConvertImage(IL_RGBA, IL_UNSIGNED_BYTE);
        unsigned char* texData = ilGetData();
        int tw = ilGetInteger(IL_IMAGE_WIDTH);
        int th = ilGetInteger(IL_IMAGE_HEIGHT);
        glGenTextures(1, &model->textureID);
        glBindTexture(GL_TEXTURE_2D, model->textureID);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, tw, th, 0, GL_RGBA, GL_UNSIGNED_BYTE, texData);
        glGenerateMipmap(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, 0);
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