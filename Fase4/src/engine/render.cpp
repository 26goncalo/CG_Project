#include "render.h"
#include "new_translation_rotation.h"
#include "camera.h"
#include "model.h"
#include "config.h"
#include "input.h"

#include <GL/glut.h>
#include <GL/glu.h>
#include <unistd.h>
#include <string.h>

extern float posX;
extern float posZ;
extern float rotationAngle;
extern float rotationAngleX;

int timebase = 0;
float frame = 0;
int indexVBOCurves = 0;

void drawModel(GLuint vbo, int vertexCount, Transform transform, int transformOrderCount,
               TransformType transformOrder[MAX_TRANSFORMS], float diffuse[3], float ambient[3],
               float specular[3], float emissive[3], float shininess)
{
    glPushMatrix();

    // Índices para cada tipo de transformação
    int tIdx = 0, animTIdx = 0, rIdxAngle = 0, rIdxTime = 0, sIdx = 0;

    for (int i = 0; i < transformOrderCount; i++)
    {
        switch (transformOrder[i])
        {
        case TRANS_TRANSLATE_STATIC:
            if (tIdx < transform.static_translations.count)
            {
                glTranslatef(transform.static_translations.values[tIdx][0],
                             transform.static_translations.values[tIdx][1],
                             transform.static_translations.values[tIdx][2]);
                tIdx++;
            }
            break;
        case TRANS_TRANSLATE_ANIMATED:
            if (animTIdx < transform.animated_translations.count)
            {
                GLuint vboCurves = modelVBOsCurves[indexVBOCurves];
                int vertexCountCurves = modelVertexCountsCurves[indexVBOCurves];
                // Aplica a translação animada (baseada na curva Catmull-Rom)
                renderCatmullRomCurve(vboCurves, vertexCountCurves);
                applyAnimatedTranslation(&transform.animated_translations, animTIdx);
                animTIdx++;
                indexVBOCurves++;
            }
            break;
        case TRANS_ROTATE_ANGLE:
            if (rIdxAngle < transform.rotationsAngle.count)
            {
                glRotatef(transform.rotationsAngle.values[rIdxAngle][0],
                          transform.rotationsAngle.values[rIdxAngle][1],
                          transform.rotationsAngle.values[rIdxAngle][2],
                          transform.rotationsAngle.values[rIdxAngle][3]);
                rIdxAngle++;
            }
            break;
        case TRANS_ROTATE_TIME:
            if (rIdxTime < transform.rotationsTime.count)
            {
                applyAnimatedRotation(&transform.rotationsTime, rIdxTime);
                rIdxTime++;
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
    float fps;
	int time;
    char s[64];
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
    for (size_t i = 0; i < modelVBOs.size(); i++)
    {
        // glColor3f(globalModelData[i].color[0], globalModelData[i].color[1], globalModelData[i].color[2]);
        drawModel(modelVBOs[i], modelVertexCounts[i], globalModelData[i].transform, 
            globalModelData[i].transformOrderCount, globalModelData[i].transformOrder, 
            globalModelData[i].diffuse, globalModelData[i].ambient, globalModelData[i].specular,
            globalModelData[i].emissive, globalModelData[i].shininess);
        if (i == modelVBOs.size()-1) indexVBOCurves = 0; 
    }

    frame++;
	time=glutGet(GLUT_ELAPSED_TIME); 
	if (time - timebase > 1000) { 
		fps = frame*1000.0/(time-timebase); 
		timebase = time; 
		frame = 0; 
		sprintf(s, "FPS: %f", fps);
		glutSetWindowTitle(s);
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
