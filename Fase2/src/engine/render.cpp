#include "render.h"
#include "camera.h"
#include "model.h"
#include "config.h"
#include "input.h"
#include <GL/glut.h>
#include <GL/glu.h>
#include <unistd.h>
#include <string.h>

// Variáveis de transformação definidas em main.cpp
extern float posX;
extern float posZ;
extern float rotationAngle;
extern float rotationAngleX;

// Função que verifica se já existe alguma figura na posição (x, z)
// int positionOccupied(GLuint vbo, Transform transform, int transformOrderCount, TransformType transformOrder[MAX_TRANSFORMS], int vertexCount) {
//     // Mapeia os dados do VBO para obter os vértices
//     glBindBuffer(GL_ARRAY_BUFFER, vbo);
//     float* vertices = (float*)glMapBuffer(GL_ARRAY_BUFFER, GL_READ_ONLY);
    
//     // Calcular a bounding box da figura a desenhar (aplicando as transformações contidas em transform)
//     float tx = 0, tz = 0;
//     float sx = 1, sz = 1;
//     if (transform.translations.count > 0) {
//         tx = transform.translations.values[0][0];
//         tz = transform.translations.values[0][2];
//     }
//     if (transform.scales.count > 0) {
//         sx = transform.scales.values[0][0];
//         sz = transform.scales.values[0][2];
//     }

//     float min_x = 100000, max_x = -100000;
//     float min_z = 100000, max_z = -100000;
//     // Calcular a bounding box do modelo a desenhar
//     // printf("%d\n", vertexCount);
//     for (int j = 0; j < vertexCount; j += 3) {
//         // Aplica a translação e depois a escala:
//         float vx = (vertices[j]   + tx) * sx;
//         float vz = (vertices[j+2] + tz) * sz;

//         if (vx < min_x) min_x = vx;
//         if (vx > max_x) max_x = vx;
//         if (vz < min_z) min_z = vz;
//         if (vz > max_z) max_z = vz;
//     }
//     // printf("Min_x:%f Max_x:%f Min_z:%f Max_z:%f\n", min_x, max_x, min_z, max_z);
//     // sleep(10);

//     // Agora, para cada modelo já desenhado, calcular a bounding box (com as suas transformações)
//     for (size_t i = 0; i < globalModelData.size(); i++) {
//         ModelData *model = &globalModelData[i];

//         float mtx = 0, mtz = 0;
//         float msx = 1, msz = 1;
//         if (model->transform.translations.count > 0) {
//             mtx = model->transform.translations.values[0][0];
//             mtz = model->transform.translations.values[0][2];
//         }
//         if (model->transform.scales.count > 0) {
//             msx = model->transform.scales.values[0][0];
//             msz = model->transform.scales.values[0][2];
//         }

//         float mmin_x = 100000, mmax_x = -100000;
//         float mmin_z = 100000, mmax_z = -100000;
//         // printf("%d\n", model->floatCount);
//         for (int j = 0; j < model->floatCount; j += 3) {
//             float vx = (model->vertices[j]   + mtx) * msx;
//             float vz = (model->vertices[j+2] + mtz) * msz;

//             if (vx < mmin_x) mmin_x = vx;
//             if (vx > mmax_x) mmax_x = vx;
//             if (vz < mmin_z) mmin_z = vz;
//             if (vz > mmax_z) mmax_z = vz;
//         }

//         // printf("mMin_x:%f mMax_x:%f mMin_z:%f mMax_z:%f\n", mmin_x, mmax_x, mmin_z, mmax_z);
//         // Verifica se as bounding boxes se interseccionam
//         if (!(max_x < mmin_x || min_x > mmax_x || max_z < mmin_z || min_z > mmax_z)) {
//             // Libera o mapeamento do VBO
//             glUnmapBuffer(GL_ARRAY_BUFFER);
//             printf("AAAAAAAAAAAAAAAAAA\n");
//             return 1;  // Colisão: a área da figura a desenhar intersecciona a de um modelo já existente
//         }
//     }

//     // Libera o mapeamento do VBO
//     glUnmapBuffer(GL_ARRAY_BUFFER);

//     return 0;  // Sem colisão
// }

void drawModel(GLuint vbo, int vertexCount, Transform transform, int transformOrderCount, TransformType transformOrder[MAX_TRANSFORMS]/*, char* modelName*/)
{
    // if(strcmp(modelName,"cylinder.3d")==0 || strcmp(modelName,"sphere.3d")==0){
    //     // Verificar se a posição está ocupada, se estiver, não desenha
    //     if (positionOccupied(vbo, transform, transformOrderCount, transformOrder, vertexCount)) {
    //         return;  // Não desenha o modelo se a posição estiver ocupada
    //     }
    // }

    glPushMatrix();

    int tIdx = 0, rIdx = 0, sIdx = 0;
    for (int i = 0; i < transformOrderCount; i++)
    {
        switch(transformOrder[i])
        {   
            case TRANS_TRANSLATE:
                if (tIdx < transform.translations.count)
                {
                    glTranslatef(transform.translations.values[tIdx][0],
                                 transform.translations.values[tIdx][1],
                                 transform.translations.values[tIdx][2]);
                    tIdx++;
                }
                break;
            case TRANS_ROTATE:
                if (rIdx < transform.rotations.count)
                {
                    glRotatef(transform.rotations.values[rIdx][0],
                              transform.rotations.values[rIdx][1],
                              transform.rotations.values[rIdx][2],
                              transform.rotations.values[rIdx][3]);
                    rIdx++;
                }
                break;
            case TRANS_SCALE:
                if (sIdx < transform.scales.count)
                {
                    glScalef(transform.scales.values[sIdx][0],
                             transform.scales.values[sIdx][1],
                             transform.scales.values[sIdx][2]);
                    sIdx++;
                }
                break;
        }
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
    //glColor3f(1.0f, 1.0f, 1.0f);
    for (size_t i = 0; i < modelVBOs.size(); i++)
    {
        glColor3f(globalModelData[i].color[0], globalModelData[i].color[1], globalModelData[i].color[2]);
        drawModel(modelVBOs[i], modelVertexCounts[i], globalModelData[i].transform, globalModelData[i].transformOrderCount, globalModelData[i].transformOrder/*, globalModelData[i].modelFile*/);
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
