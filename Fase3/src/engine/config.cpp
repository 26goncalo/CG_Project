#include "config.h"
#include "camera.h"
#include "model.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <float.h>

int windowWidth = 800;
int windowHeight = 600;
float camFov = 60.0f, camNear = 1.0f, camFar = 100.0f;
float camRadius;

extern float camPos[3];
extern float camLookAt[3];
extern float camUp[3];

// Função recursiva para fazer parsing dos grupos e das transformações
void parseGroup(FILE *f, Transform *parentTransform, TransformType transformOrder[MAX_TRANSFORMS], int transformOrderCount)
{
    char line[256];
    Transform currentTransform = *parentTransform;
    float color[3] = {1.0f, 1.0f, 1.0f};
    while (fgets(line, sizeof(line), f))
    {
        char *comment = strstr(line, "<!--");
        if (comment != NULL)
            *comment = '\0';
        // Se a linha ficar vazia ou só com espaços, ignora-a
        if (strlen(line) == 0 || strspn(line, " \t\n") == strlen(line))
            continue;
        // Se encontrar um bloco de transformações
        if (strstr(line, "<transform") != NULL)
        {
            // Processa o conteúdo do bloco de transformações
            while (fgets(line, sizeof(line), f))
            {
                comment = strstr(line, "<!--");
                if (comment != NULL)
                    *comment = '\0';
                if (strlen(line) == 0 || strspn(line, " \t\n") == strlen(line))
                    continue;
                if (strstr(line, "</transform>") != NULL)
                    break;
                // Processa a tag <translate>
                if (strstr(line, "<translate") != NULL) {
                    // Verifica se é uma animação (tem atributo 'time')
                    char* timeAttr = strstr(line, "time = ");
                    if (timeAttr != NULL) {
                        // ---- TRANSLATE ANIMADO ----
                        int idx = currentTransform.animated_translations.count;
                
                        // Extrai tempo
                        sscanf(timeAttr, "time = \"%f\"", &currentTransform.animated_translations.time[idx]);
                
                        // Extrai align
                        currentTransform.animated_translations.align[idx] = strstr(line, "align") && strstr(line, "\"true\"");
                
                        // Vai lendo as linhas seguintes com os pontos
                        int numPontos = 0;
                        while (fgets(line, sizeof(line), f)) {
                            if (strstr(line, "</translate>") != NULL) break;
                
                            float x, y, z;
                            if (sscanf(line, " <point x = \"%f\" y = \"%f\" z = \"%f\"", &x, &y, &z) == 3) {
                                currentTransform.animated_translations.points[idx][numPontos][0] = x;
                                currentTransform.animated_translations.points[idx][numPontos][1] = y;
                                currentTransform.animated_translations.points[idx][numPontos][2] = z;
                                numPontos++;
                            }
                        }
                
                        currentTransform.animated_translations.numPoints[idx] = numPontos;
                        currentTransform.animated_translations.count++;
                        transformOrder[transformOrderCount++] = TRANS_TRANSLATE_ANIMATED;
                
                    } else if (currentTransform.static_translations.count < MAX_TRANSFORMS) {
                        // ---- TRANSLATE ESTÁTICO ----
                        int idx = currentTransform.static_translations.count;
                        sscanf(line, " <translate x = \"%f\" y = \"%f\" z = \"%f\"",
                               &currentTransform.static_translations.values[idx][0],
                               &currentTransform.static_translations.values[idx][1],
                               &currentTransform.static_translations.values[idx][2]);
                        currentTransform.static_translations.count++;
                        transformOrder[transformOrderCount++] = TRANS_TRANSLATE_STATIC;
                    }
                }
                
                // Processa a tag <rotate>
                if (strstr(line, "<rotate") != NULL) {
                    // Verifica se é rotação por tempo
                    if (strstr(line, "time") != NULL && currentTransform.rotationsTime.count < MAX_TRANSFORMS) {
                        int idx = currentTransform.rotationsTime.count;
                        if (sscanf(line, " <rotate time = \"%f\" x = \"%f\" y = \"%f\" z = \"%f\"",
                                   &currentTransform.rotationsTime.values[idx][0],
                                   &currentTransform.rotationsTime.values[idx][1],
                                   &currentTransform.rotationsTime.values[idx][2],
                                   &currentTransform.rotationsTime.values[idx][3]) == 4) {
                            currentTransform.rotationsTime.count++;
                            transformOrder[transformOrderCount++] = TRANS_ROTATE_TIME;
                        }
                    }
                    // Caso contrário, é rotação por ângulo
                    else if (strstr(line, "angle") != NULL && currentTransform.rotationsAngle.count < MAX_TRANSFORMS) {
                        int idx = currentTransform.rotationsAngle.count;
                        if (sscanf(line, " <rotate angle = \"%f\" x = \"%f\" y = \"%f\" z = \"%f\"",
                                   &currentTransform.rotationsAngle.values[idx][0],
                                   &currentTransform.rotationsAngle.values[idx][1],
                                   &currentTransform.rotationsAngle.values[idx][2],
                                   &currentTransform.rotationsAngle.values[idx][3]) == 4) {
                            currentTransform.rotationsAngle.count++;
                            transformOrder[transformOrderCount++] = TRANS_ROTATE_ANGLE;
                        }
                    }
                }

                // Processa a tag <scale>
                if (strstr(line, "<scale") != NULL && currentTransform.scales.count < MAX_TRANSFORMS)
                {
                    int idx = currentTransform.scales.count;
                    sscanf(line, " <scale x = \"%f\" y = \"%f\" z = \"%f\"",
                           &currentTransform.scales.values[idx][0],
                           &currentTransform.scales.values[idx][1],
                           &currentTransform.scales.values[idx][2]);
                    currentTransform.scales.count++;
                    transformOrder[transformOrderCount++] = TRANS_SCALE;
                }
            }
        }
        // Se encontrar um bloco de modelos
        else if (strstr(line, "<models") != NULL)
        {
            // Processa o conteúdo do bloco de modelos
            while (fgets(line, sizeof(line), f))
            {
                comment = strstr(line, "<!--");
                if (comment != NULL)
                    *comment = '\0';
                if (strlen(line) == 0 || strspn(line, " \t\n") == strlen(line))
                    continue;
                if (strstr(line, "</models>") != NULL)
                    break;
                if (strstr(line, "<model") != NULL)
                {
                    char modelName[256];
                    if (sscanf(line, " <model file = \"%255[^\"]\"", modelName) == 1)
                    {
                        // Adiciona o modelo com a transformação acumulada
                        addModelFile(modelName, currentTransform, transformOrder, transformOrderCount, color);
                    }
                }
            }
        }
        // Se encontrar a tag <color>, processa-a
        else if (strstr(line, "<color") != NULL)
        {
            if (sscanf(line, " <color r = \"%f\" g = \"%f\" b = \"%f\"",
                       &color[0], &color[1], &color[2]) == 3)
            {
            }
        }
        // Se encontrar um subgrupo, processa-o recursivamente
        else if (strstr(line, "<group") != NULL)
        {
            parseGroup(f, &currentTransform, transformOrder, transformOrderCount);
        }
        // Se encontrar o fim do grupo, retorna
        else if (strstr(line, "</group>") != NULL)
        {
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
        // Remove comentário inline, se existir
        char *comment = strstr(line, "<!--");
        if (comment != NULL)
            *comment = '\0';

        // Se a linha for vazia ou conter só espaços, ignora-a
        if (strlen(line) == 0 || strspn(line, " \t\n") == strlen(line))
            continue;
        // Tag <window>
        if (strstr(line, "<window") != NULL)
        {
            int w, h;
            if (sscanf(line, " <window width = \"%d\" height = \"%d\"", &w, &h) == 2)
            {
                windowWidth = w;
                windowHeight = h;
            }
        }
        // Tag <position> da câmera
        else if (strstr(line, "<position") != NULL)
        {
            float x, y, z;
            if (sscanf(line, " <position x = \"%f\" y = \"%f\" z = \"%f\"", &x, &y, &z) == 3)
            {
                camPos[0] = x;
                camPos[1] = y;
                camPos[2] = z;
                camRadius = sqrt( (camPos[0]) * (camPos[0]) +
                      (camPos[1]) * (camPos[1]) +
                      (camPos[2]) * (camPos[2]) );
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
            if (sscanf(line, " <lookAt x = \"%f\" y = \"%f\" z = \"%f\"", &x, &y, &z) == 3)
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
            if (sscanf(line, " <up x = \"%f\" y = \"%f\" z = \"%f\"", &x, &y, &z) == 3)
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
            if (sscanf(line, " <projection fov = \"%f\" near = \"%f\" far = \"%f\"", &fov, &near, &far) == 3)
            {
                camFov = fov;
                camNear = near;
                camFar = far;
            }
        }
        // Se encontrar um grupo, chama a função recursiva para fazer parsing do grupo
        else if (strstr(line, "<group") != NULL)
        {
            Transform rootTransform = {
                {0, {{0}}}, // Translates: vazio
                {0, {{0}}}, // Rotates: vazio
                {0, {{1}}}  // Scales: identidade
            };
            TransformType transformOrder[MAX_TRANSFORMS];
            int transformOrderCount = 0;
            parseGroup(f, &rootTransform, transformOrder, transformOrderCount);
        }
    }
    fclose(f);
}