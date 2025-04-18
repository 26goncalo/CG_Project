#ifndef CAMERA_H
#define CAMERA_H

// Atualiza a posição da câmara com base em coordenadas esféricas
void updateCameraPosition();

// Variáveis globais da câmara
extern float camRadius;
extern float camTheta;
extern float camPhi;
extern float camX;
extern float camY;
extern float camZ;
extern float camPos[3];
extern float camLookAt[3];
extern float camUp[3];

#endif // CAMERA_H
