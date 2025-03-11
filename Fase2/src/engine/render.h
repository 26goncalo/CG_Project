#ifndef RENDER_H
#define RENDER_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <GL/glew.h>

    // Funções de renderização
    void renderScene(void);
    void changeSize(int w, int h);
    void drawModel(GLuint vbo, int vertexCount);

#ifdef __cplusplus
}
#endif

#endif // RENDER_H
