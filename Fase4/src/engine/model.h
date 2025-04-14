#ifndef MODEL_H
#define MODEL_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <GL/glew.h>
#include <config.h>


    // Estrutura para armazenar dados do modelo
    typedef struct
    {
        float *vertices; // Array de floats (3 por vértice)
        int floatCount;  // Total de floats armazenados
        int capacity;    // Capacidade atual do array
        char modelFile[256];
        Transform transform;
        TransformType transformOrder[MAX_TRANSFORMS]; // Ordem das transformações
        int transformOrderCount; 
        float color[3];
    } ModelData;

    void initModelData(ModelData *model);
    void addModelVertex(ModelData *model, float x, float y, float z);
    void readModelFromFile(ModelData *modelData);
    GLuint createModelVBO(ModelData modelData, int *vertexCountOut);
    void loadModel(ModelData model);
    void addModelFile(const char *filename, Transform transform, TransformType transformOrder[MAX_TRANSFORMS], int transformOrderCount, float colors[3]);
    GLuint createCatmullVBO(TranslationAnimated* ta, int idx, int npoints);

#ifdef __cplusplus
}
#endif

// Variáveis globais para armazenar os nomes dos modelos e seus VBOs
#ifdef __cplusplus
#include <vector>
#include <string>
extern std::vector<ModelData> globalModelData;
extern std::vector<GLuint> modelVBOs;
extern std::vector<int> modelVertexCounts;
extern std::vector<GLuint> modelVBOsCurves;
extern std::vector<int> modelVertexCountsCurves;
#endif

#endif // MODEL_H
