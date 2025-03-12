#include "render.h"
#include "camera.h"
#include "model.h"
#include "config.h"
#include "input.h"
#include <GL/glut.h>
#include <GL/glu.h>

// Variáveis de transformação definidas em main.cpp
extern float posX;
extern float posZ;
extern float rotationAngle;
extern float rotationAngleX;

void drawModel(GLuint vbo, int vertexCount, Transform transform)
{
    glPushMatrix();

    // 1. Translação
    for (int i = 0; i < transform.translations.count; i++)
    {
        glTranslatef(transform.translations.values[i][0],
                     transform.translations.values[i][1],
                     transform.translations.values[i][2]);
    }

    // 2. Rotação (ângulo em graus, eixo XYZ)
    for (int i = 0; i < transform.rotations.count; i++)
    {
        glRotatef(transform.rotations.values[i][0],  // Ângulo
                  transform.rotations.values[i][1],  // X
                  transform.rotations.values[i][2],  // Y
                  transform.rotations.values[i][3]); // Z
    }

    // 3. Escala
    for (int i = 0; i < transform.scales.count; i++)
    {
        glScalef(transform.scales.values[i][0],
                 transform.scales.values[i][1],
                 transform.scales.values[i][2]);
    }

    // Desenha o modelo
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, 0);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glDisableClientState(GL_VERTEX_ARRAY);

    glPopMatrix();
}

void renderScene(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    updateCameraPosition();
    gluLookAt(camPos[0], camPos[1], camPos[2],
              camLookAt[0], camLookAt[1], camLookAt[2],
              camUp[0], camUp[1], camUp[2]);

    // Aplica a escala global
    glScalef(scaleFactor, scaleFactor, scaleFactor);

    // Desenha os eixos
    glBegin(GL_LINES);
    // Eixo X (vermelho)
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-10000.0f, 0.0f, 0.0f);
    glVertex3f(10000.0f, 0.0f, 0.0f);
    // Eixo Y (verde)
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, -10000.0f, 0.0f);
    glVertex3f(0.0f, 10000.0f, 0.0f);
    // Eixo Z (azul)
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, -10000.0f);
    glVertex3f(0.0f, 0.0f, 10000.0f);
    glEnd();

    // Aplica transformações na figura
    glTranslatef(posX, 0.0f, posZ);
    glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);
    glRotatef(rotationAngleX, 1.0f, 0.0f, 0.0f);

    // Desenha todos os modelos carregados
    glColor3f(1.0f, 1.0f, 1.0f);
    for (size_t i = 0; i < modelVBOs.size(); i++)
    {
        drawModel(modelVBOs[i], modelVertexCounts[i], globalModelData[i].transform);
    }

    glutSwapBuffers();
}

void changeSize(int w, int h)
{
    if (h == 0)
        h = 1;
    float ratio = w * 1.0f / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glViewport(0, 0, w, h);
    gluPerspective(camFov, ratio, camNear, camFar);
    glMatrixMode(GL_MODELVIEW);
}
