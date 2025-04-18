#ifndef MODEL_H
#define MODEL_H

#include <GL/glew.h>
#include <config.h>

#ifdef __cplusplus
extern "C"
{
#endif

// Estrutura para armazenar dados do modelo
typedef struct
{
    float *vertices; // Array de floats (3 por vértice)
    float *normais; // Array de floats (3 por normal)
    float *texturas; // Array de floats (3 por vértice para texturas)
    GLuint textureID;
    int floatCount;  // Total de floats armazenados
    int coordenadasCount; //Total de coordenadas (u,v) no array texturas
    int capacity;    // Capacidade atual do array
    char modelFile[256];
    Transform transform;
    TransformType transformOrder[MAX_TRANSFORMS]; // Ordem das transformações
    int transformOrderCount; 
    float diffuse[4];
    float ambient[4];
    float specular[4];
    float emissive[4];
    float shininess;
    char textureFile[256];
} ModelData;

void initModelData(ModelData *model);
void addModelVertexAndNormal(ModelData *model, float vx, float vy, float vz, float nx, float ny, float nz, float u, float v);
void readModelFromFile(ModelData *modelData);
GLuint createModelVBO(ModelData modelData, int *vertexCountOut);
GLuint createNormalsVBO(ModelData modelData);
GLuint createTexturesVBO(ModelData modelData);
void loadModel(ModelData *model);
void loadTexture(ModelData *model);
void addModelFile(const char *filename, Transform transform, TransformType transformOrder[MAX_TRANSFORMS], int transformOrderCount, float diffuse[3], float ambient[3], float specular[3], float emissive[3], float shininess, const char *textureFile);
GLuint createCatmullVBO(TranslationAnimated* ta, int idx, int npoints);

#ifdef __cplusplus
}
#endif

// Variáveis globais para armazenar os nomes dos modelos e os seus VBOs
#ifdef __cplusplus
#include <vector>
#include <string>
extern std::vector<ModelData> globalModelData;
extern std::vector<GLuint> modelVBOs;
extern std::vector<GLuint> normalVBOs;
extern std::vector<GLuint> textureVBOs;
extern std::vector<int> modelVertexCounts;
extern std::vector<GLuint> modelVBOsCurves;
extern std::vector<int> modelVertexCountsCurves;
#endif

#endif // MODEL_H
