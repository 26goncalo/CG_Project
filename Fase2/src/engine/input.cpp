#include "input.h"
#include <GL/glut.h>
#include "camera.h"

extern float posX;
extern float posZ;
extern float rotationAngle;
extern float rotationAngleX;
extern float viewerX;
extern float viewerZ;

float scaleFactor = 1.0f; // Valor inicial (sem escala)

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
    case '+': // Zoom In (aumenta escala)
        scaleFactor *= 1.01f;
        break;
    case '-': // Zoom Out (diminui escala)
        scaleFactor *= 0.99f;
        break;
    default:
        break;
    }
    glutPostRedisplay();
}

void processSpecialKeys(int key, int xx, int yy)
{
    float moveStep = 0.1f;
    switch (key)
    {
    case GLUT_KEY_UP: // move para a frente
        viewerZ -= moveStep;
        break;
    case GLUT_KEY_DOWN: // move para trás
        viewerZ += moveStep;
        break;
    case GLUT_KEY_LEFT: // move para a esquerda
        viewerX -= moveStep;
        break;
    case GLUT_KEY_RIGHT: // move para a direita
        viewerX += moveStep;
        break;
    default:
        break;
    }
    extern void updateCameraPosition();
    updateCameraPosition();
    glutPostRedisplay();
}
