#include "camera.h"
#include <math.h>

float camRadius = 5.0f;
float camTheta = 3.14159f / 4;
float camPhi = 3.14159f / 4;
float camX, camY, camZ;
float camPos[3] = {0.0f, 0.0f, 0.0f};
float viewerX = 0.0f, viewerY = 0.0f, viewerZ = 0.0f;
float camLookAt[3];
float camUp[3] = {0.0f, 1.0f, 0.0f};

void updateCameraPosition()
{
    camX = viewerX + camRadius * sin(camTheta) * sin(camPhi);
    camY = viewerY + camRadius * cos(camPhi);
    camZ = viewerZ + camRadius * cos(camTheta) * sin(camPhi);
    camPos[0] = camX;
    camPos[1] = camY;
    camPos[2] = camZ;
    camLookAt[0] = viewerX;
    camLookAt[1] = viewerY;
    camLookAt[2] = viewerZ;
}
