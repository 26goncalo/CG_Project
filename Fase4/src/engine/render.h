#ifndef RENDER_H
#define RENDER_H

#ifdef __cplusplus
#include <model.h>
#include "new_translation_rotation.h"
extern "C"
{
#endif

#include <GL/glew.h>
    // Funções de renderização
    void renderScene(void);
    void changeSize(int w, int h);
    void drawModel(GLuint vbo, int vertexCount, Transform transform, int transformOrderCount,
        TransformType transformOrder[MAX_TRANSFORMS], float diffuse[3], float ambient[3],
        float specular[3], float emissive[3], float shininess, GLuint normalVBO);
    void setupLights();

#ifdef __cplusplus
}
#endif

#endif // RENDER_H
