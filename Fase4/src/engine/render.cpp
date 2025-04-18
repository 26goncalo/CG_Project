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
               float specular[3], float emissive[3], float shininess, GLuint normalVBO, GLuint textureVBO)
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
    glEnableClientState(GL_VERTEX_ARRAY);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glVertexPointer(3, GL_FLOAT, 0, 0);
    
    glEnableClientState(GL_NORMAL_ARRAY);
    glBindBuffer(GL_ARRAY_BUFFER, normalVBO);
    glNormalPointer(GL_FLOAT,0,0);

    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glBindBuffer(GL_ARRAY_BUFFER, textureVBO);
    glTexCoordPointer(2, GL_FLOAT, 0, 0);

    glDrawArrays(GL_TRIANGLES, 0, vertexCount);

    glDisableClientState(GL_VERTEX_ARRAY);
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);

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

    setupLights();

    // Aplica a escala global
    glScalef(scaleFactor, scaleFactor, scaleFactor);

    glDisable(GL_LIGHTING);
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
    glEnable(GL_LIGHTING);

    // Aplica transformações à figura
    glTranslatef(posX, 0.0f, posZ);
    glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);
    glRotatef(rotationAngleX, 1.0f, 0.0f, 0.0f);

    // Desenha todos os modelos carregados
    for (size_t i = 0; i < modelVBOs.size(); i++)
    {
        glBindTexture(GL_TEXTURE_2D, globalModelData[i].textureID);
        glMaterialfv (GL_FRONT, GL_AMBIENT, globalModelData[i].ambient);
	    glMaterialfv (GL_FRONT, GL_DIFFUSE, globalModelData[i].diffuse);
	    glMaterialfv (GL_FRONT, GL_SPECULAR, globalModelData[i].specular);
        glMaterialfv(GL_FRONT, GL_EMISSION, globalModelData[i].emissive);
	    glMaterialf (GL_FRONT, GL_SHININESS, globalModelData[i].shininess);
        drawModel(modelVBOs[i], modelVertexCounts[i], globalModelData[i].transform, 
            globalModelData[i].transformOrderCount, globalModelData[i].transformOrder, 
            globalModelData[i].diffuse, globalModelData[i].ambient, globalModelData[i].specular,
            globalModelData[i].emissive, globalModelData[i].shininess, normalVBOs[i], textureVBOs[i]);
        if (i == modelVBOs.size()-1) indexVBOCurves = 0; 
        glBindTexture(GL_TEXTURE_2D, 0);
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

void setupLights() {
    float diffuse[4]  = {1.0f, 1.0f, 1.0f, 1.0f};  // branco
    float specular[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    for (size_t i = 0; i < globalLights.size(); i++) {
        GLenum lightID = GL_LIGHT0 + i;
        
        // Configura os parâmetros de iluminação com base no tipo da luz
        if (strcmp(globalLights[i].type, "point") == 0) {
            float pos[4] = { globalLights[i].posX, globalLights[i].posY, globalLights[i].posZ, 1.0f };
            glLightfv(lightID, GL_POSITION, pos);
        }
        else if (strcmp(globalLights[i].type, "directional") == 0) {
            float pos[4] = { globalLights[i].dirX, globalLights[i].dirY, globalLights[i].dirZ, 0.0f };
            glLightfv(lightID, GL_POSITION, pos);
        }
        else if (strcmp(globalLights[i].type, "spot") == 0) {
            float pos[4] = { globalLights[i].posX, globalLights[i].posY, globalLights[i].posZ, 1.0f };
            float direction[3] = { globalLights[i].dirX, globalLights[i].dirY, globalLights[i].dirZ };
            glLightfv(lightID, GL_POSITION, pos);
            glLightfv(lightID, GL_SPOT_DIRECTION, direction);
            glLightf(lightID, GL_SPOT_CUTOFF, globalLights[i].cutoff);
        }
        glLightfv(lightID, GL_DIFFUSE, diffuse);
        glLightfv(lightID, GL_SPECULAR, specular);
    }
}