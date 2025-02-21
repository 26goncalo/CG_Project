#include "input.h"
#include <GL/glut.h>
#include "camera.h"

// Variáveis de transformação definidas em main.cpp
extern float posX;
extern float posZ;
extern float rotationAngle;
extern float rotationAngleX;

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'w':
        posZ -= 0.1f;
        break;
    case 's':
        posZ += 0.1f;
        break;
    case 'a':
        posX -= 0.1f;
        break;
    case 'd':
        posX += 0.1f;
        break;
    case 'q':
        rotationAngle -= 5.0f;
        break;
    case 'e':
        rotationAngle += 5.0f;
        break;
    case 'r':
        rotationAngleX -= 5.0f;
        break;
    case 'f':
        rotationAngleX += 5.0f;
        break;
    default:
        break;
    }
    glutPostRedisplay();
}

void processSpecialKeys(int key, int xx, int yy)
{
    extern float camTheta;
    extern float camPhi;
    switch (key)
    {
    case GLUT_KEY_LEFT:
        camTheta -= 0.1f;
        break;
    case GLUT_KEY_RIGHT:
        camTheta += 0.1f;
        break;
    case GLUT_KEY_UP:
        if (camPhi - 0.1f > 0)
            camPhi -= 0.1f;
        break;
    case GLUT_KEY_DOWN:
        if (camPhi + 0.1f < 3.14159f)
            camPhi += 0.1f;
        break;
    default:
        break;
    }
    extern void updateCameraPosition();
    updateCameraPosition();
    glutPostRedisplay();
}
