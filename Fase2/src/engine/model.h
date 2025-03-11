#ifndef MODEL_H
#define MODEL_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <GL/glew.h>

    // Estrutura para armazenar dados do modelo
    typedef struct
    {
        float *vertices; // Array de floats (3 por vértice)
        int floatCount;  // Total de floats armazenados
        int capacity;    // Capacidade atual do array
    } ModelData;

    void initModelData(ModelData *model);
    void addModelVertex(ModelData *model, float x, float y, float z);
    ModelData readModelFromFile(const char *filename);
    GLuint createModelVBO(ModelData modelData, int *vertexCountOut);
    void loadModel(const char *filename);
    void addModelFile(const char *filename); // Para adicionar o nome do modelo

#ifdef __cplusplus
}
#endif

// Variáveis globais para armazenar os nomes dos modelos e seus VBOs
#ifdef __cplusplus
#include <vector>
#include <string>
extern std::vector<std::string> modelFiles;
extern std::vector<GLuint> modelVBOs;
extern std::vector<int> modelVertexCounts;
#endif

#endif // MODEL_H
