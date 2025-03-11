#include "config.h"
#include "camera.h"
#include "model.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int windowWidth = 800;
int windowHeight = 600;
float camFov = 60.0f, camNear = 1.0f, camFar = 100.0f;

extern float camPos[3];
extern float camLookAt[3];
extern float camUp[3];


// Função recursiva para fazer parsing dos grupos e das transformações
void parseGroup(FILE *f) {
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        // Se encontrar um bloco de transformações
        if (strstr(line, "<transform") != NULL) {
            // Processa o conteúdo do bloco de transformações
            while (fgets(line, sizeof(line), f)) {
                if (strstr(line, "</transform>") != NULL)
                    break;
                // Processa a tag <translate>
                if (strstr(line, "<translate") != NULL) {
                    float tx, ty, tz;
                    if (sscanf(line, " <translate x=\"%f\" y=\"%f\" z=\"%f\"", &tx, &ty, &tz) == 3) {
                        // Exemplo: addTranslation(tx, ty, tz);
                        printf("Parsed translate: x=%f, y=%f, z=%f\n", tx, ty, tz);
                    }
                }
                // Processa a tag <rotate>
                if (strstr(line, "<rotate") != NULL) {
                    float angle, rx, ry, rz;
                    if (sscanf(line, " <rotate angle=\"%f\" x=\"%f\" y=\"%f\" z=\"%f\"", &angle, &rx, &ry, &rz) == 4) {
                        // Exemplo: addRotation(angle, rx, ry, rz);
                        printf("Parsed rotate: angle=%f, x=%f, y=%f, z=%f\n", angle, rx, ry, rz);
                    }
                }
                // Processa a tag <scale>
                if (strstr(line, "<scale") != NULL) {
                    float sx, sy, sz;
                    if (sscanf(line, " <scale x=\"%f\" y=\"%f\" z=\"%f\"", &sx, &sy, &sz) == 3) {
                        // Exemplo: addScale(sx, sy, sz);
                        printf("Parsed scale: x=%f, y=%f, z=%f\n", sx, sy, sz);
                    }
                }
            }
        }
        // Se encontrar um bloco de modelos
        else if (strstr(line, "<models") != NULL) {
            // Processa o conteúdo do bloco de modelos
            while (fgets(line, sizeof(line), f)) {
                if (strstr(line, "</models>") != NULL)
                    break;
                if (strstr(line, "<model") != NULL) {
                    char modelName[256];
                    if (sscanf(line, " <model file=\"%255[^\"]\"", modelName) == 1) {
                        addModelFile(modelName);
                    }
                }
            }
        }
        // Se encontrar um subgrupo, processa-o recursivamente
        else if (strstr(line, "<group") != NULL) {
            parseGroup(f);
        }
        // Se encontrar o fim do grupo, retorna
        else if (strstr(line, "</group>") != NULL) {
            return;
        }
    }
}


// Função que lê o arquivo XML e atualiza as variáveis globais
void parseConfigFile(const char *filename)
{
    char filePath[256];
    sprintf(filePath, "../../../tests/%s", filename); // caminho relativo
    FILE *f = fopen(filePath, "r");
    if (!f)
    {
        printf("Arquivo .xml não encontrado\n");
        return;
    }
    char line[256];
    while (fgets(line, sizeof(line), f))
    {
        // Tag <window>
        if (strstr(line, "<window") != NULL)
        {
            int w, h;
            if (sscanf(line, " <window width=\"%d\" height=\"%d\"", &w, &h) == 2)
            {
                windowWidth = w;
                windowHeight = h;
            }
        }
        // Tag <position> da câmera
        else if (strstr(line, "<position") != NULL)
        {
            float x, y, z;
            if (sscanf(line, " <position x=\"%f\" y=\"%f\" z=\"%f\"", &x, &y, &z) == 3)
            {
                camPos[0] = x;
                camPos[1] = y;
                camPos[2] = z;
                // Calcula coordenadas esféricas para a câmera
                float r = sqrt(x * x + y * y + z * z);
                if (r > 0)
                {
                    camPhi = acos(y / r);
                    camTheta = atan2(x, z);
                }
            }
        }
        // Tag <lookAt>
        else if (strstr(line, "<lookAt") != NULL)
        {
            float x, y, z;
            if (sscanf(line, " <lookAt x=\"%f\" y=\"%f\" z=\"%f\"", &x, &y, &z) == 3)
            {
                camLookAt[0] = x;
                camLookAt[1] = y;
                camLookAt[2] = z;
            }
        }
        // Tag <up>
        else if (strstr(line, "<up") != NULL)
        {
            float x, y, z;
            if (sscanf(line, " <up x=\"%f\" y=\"%f\" z=\"%f\"", &x, &y, &z) == 3)
            {
                camUp[0] = x;
                camUp[1] = y;
                camUp[2] = z;
            }
        }
        // Tag <projection>
        else if (strstr(line, "<projection") != NULL)
        {
            float fov, near, far;
            if (sscanf(line, " <projection fov=\"%f\" near=\"%f\" far=\"%f\"", &fov, &near, &far) == 3)
            {
                camFov = fov;
                camNear = near;
                camFar = far;
            }
        }
        // Se encontrar um grupo, chama a função recursiva para fazer parsing do grupo
        else if (strstr(line, "<group") != NULL)
        {
            parseGroup(f);
        }
    }
    fclose(f);
}
