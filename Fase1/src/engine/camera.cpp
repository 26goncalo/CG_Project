#include "camera.h"
#include <math.h>

float camRadius = 5.0f;
float camTheta = 3.14159f / 4;
float camPhi = 3.14159f / 4;
float camX, camY, camZ;
float camPos[3] = {0.0f, 0.0f, 0.0f};
float camLookAt[3] = {0.0f, 0.0f, 0.0f};
float camUp[3] = {0.0f, 1.0f, 0.0f};

void updateCameraPosition()
{
    camX = camRadius * sin(camTheta) * sin(camPhi);
    camY = camRadius * cos(camPhi);
    camZ = camRadius * cos(camTheta) * sin(camPhi);
    camPos[0] = camX;
    camPos[1] = camY;
    camPos[2] = camZ;
}
