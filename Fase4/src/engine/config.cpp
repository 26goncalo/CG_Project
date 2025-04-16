#include "config.h"
#include "camera.h"
#include "model.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <float.h>
#include <string>

#ifdef __cplusplus
#include <vector>
#endif

int windowWidth = 800;          
int windowHeight = 600;       
float camFov = 45.0f;           
float camNear = 0.1f;           
float camFar = 100.0f;         
float camRadius = 10.0f;        

TransformType transformOrder[MAX_TRANSFORMS];
int transformOrderCount = 0;

std::vector<Light> globalLights;

// Função recursiva para fazer parsing dos grupos e das transformações
void parseGroup(FILE *f, Transform *parentTransform, TransformType transformOrder[MAX_TRANSFORMS], int transformOrderCount)
{
    char line[256];
    Transform currentTransform = *parentTransform;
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
                if (strstr(line, "<translate") != NULL)
                {
                    // Verifica se é uma animação (tem atributo 'time')
                    char *timeAttr = strstr(line, "time = ");
                    if (timeAttr != NULL)
                    {
                        // ---- TRANSLATE ANIMADO ----
                        int idx = currentTransform.animated_translations.count;

                        // Extrai tempo
                        sscanf(timeAttr, "time = \"%f\"", &currentTransform.animated_translations.time[idx]);

                        // Extrai align
                        currentTransform.animated_translations.align[idx] = strstr(line, "align") && strstr(line, "\"true\"");

                        // Vai lendo as linhas seguintes com os pontos
                        int numPontos = 0;
                        while (fgets(line, sizeof(line), f))
                        {
                            if (strstr(line, "</translate>") != NULL)
                                break;

                            float x, y, z;
                            if (sscanf(line, " <point x = \"%f\" y = \"%f\" z = \"%f\"", &x, &y, &z) == 3)
                            {
                                currentTransform.animated_translations.points[idx][numPontos][0] = x;
                                currentTransform.animated_translations.points[idx][numPontos][1] = y;
                                currentTransform.animated_translations.points[idx][numPontos][2] = z;
                                numPontos++;
                            }
                        }

                        currentTransform.animated_translations.numPoints[idx] = numPontos;
                        currentTransform.animated_translations.count++;
                        transformOrder[transformOrderCount++] = TRANS_TRANSLATE_ANIMATED;
                    }
                    else if (currentTransform.static_translations.count < MAX_TRANSFORMS)
                    {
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
                if (strstr(line, "<rotate") != NULL)
                {
                    // Verifica se é rotação por tempo
                    if (strstr(line, "time") != NULL && currentTransform.rotationsTime.count < MAX_TRANSFORMS)
                    {
                        int idx = currentTransform.rotationsTime.count;
                        if (sscanf(line, " <rotate time = \"%f\" x = \"%f\" y = \"%f\" z = \"%f\"",
                                   &currentTransform.rotationsTime.values[idx][0],
                                   &currentTransform.rotationsTime.values[idx][1],
                                   &currentTransform.rotationsTime.values[idx][2],
                                   &currentTransform.rotationsTime.values[idx][3]) == 4)
                        {
                            currentTransform.rotationsTime.count++;
                            transformOrder[transformOrderCount++] = TRANS_ROTATE_TIME;
                        }
                    }
                    // Caso contrário, é rotação por ângulo
                    else if (strstr(line, "angle") != NULL && currentTransform.rotationsAngle.count < MAX_TRANSFORMS)
                    {
                        int idx = currentTransform.rotationsAngle.count;
                        if (sscanf(line, " <rotate angle = \"%f\" x = \"%f\" y = \"%f\" z = \"%f\"",
                                   &currentTransform.rotationsAngle.values[idx][0],
                                   &currentTransform.rotationsAngle.values[idx][1],
                                   &currentTransform.rotationsAngle.values[idx][2],
                                   &currentTransform.rotationsAngle.values[idx][3]) == 4)
                        {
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
                    char textureFile[256];
                    // Define valores padrão para o material
                    float diffuse[4] = {200.0f/255.0f, 200.0f/255.0f, 200.0f/255.0f, 1.0f};
                    float ambient[4] = {50.0f/255.0f, 50.0f/255.0f, 50.0f/255.0f, 1.0f};
                    float specular[4] = {0.0f, 0.0f, 0.0f, 1.0f};
                    float emissive[4] = {0.0f, 0.0f, 0.0f, 1.0f};
                    float shininess = 0.0f;
                    if (sscanf(line, " <model file = \"%255[^\"]\"", modelName) == 1)
                    {
                        char fullPathTextureFile[512];
                        while (fgets(line, sizeof(line), f))
                        {
                            if (strstr(line, "</model>") != NULL)
                                break;
                            // Processa a tag <texture>
                            if (strstr(line, "<texture") != NULL)
                            {
                                sscanf(line, " <texture file = \"%255[^\"]\"", textureFile);
                                snprintf(fullPathTextureFile, sizeof(fullPathTextureFile), "../../../tests/%s", textureFile);
                            }
                            // Processa o bloco de cor
                            if (strstr(line, "<diffuse") != NULL)
                            {
                                sscanf(line, " <diffuse R = \"%f\" G = \"%f\" B = \"%f\"",
                                       &diffuse[0], &diffuse[1], &diffuse[2]);
                                diffuse[0] = diffuse[0]/255.0f;
                                diffuse[1] = diffuse[1]/255.0f;
                                diffuse[2] = diffuse[2]/255.0f;
                                diffuse[3] = 1.0f;
                            }
                            if (strstr(line, "<ambient") != NULL)
                            {
                                sscanf(line, " <ambient R = \"%f\" G = \"%f\" B = \"%f\"",
                                       &ambient[0], &ambient[1], &ambient[2]);
                                ambient[0] = ambient[0]/255.0f;
                                ambient[1] = ambient[1]/255.0f;
                                ambient[2] = ambient[2]/255.0f;
                                ambient[3] = 1.0f;
                            }
                            if (strstr(line, "<specular") != NULL)
                            {
                                sscanf(line, " <specular R = \"%f\" G = \"%f\" B = \"%f\"",
                                       &specular[0], &specular[1], &specular[2]);
                                specular[0] = specular[0]/255.0f;
                                specular[1] = specular[1]/255.0f;
                                specular[2] = specular[2]/255.0f;
                                specular[3] = 1.0f;
                            }
                            if (strstr(line, "<emissive") != NULL)
                            {
                                sscanf(line, " <emissive R = \"%f\" G = \"%f\" B = \"%f\"",
                                       &emissive[0], &emissive[1], &emissive[2]);
                                emissive[0] = emissive[0]/255.0f;
                                emissive[1] = emissive[1]/255.0f;
                                emissive[2] = emissive[2]/255.0f;
                                emissive[3] = 1.0f;
                            }
                            if (strstr(line, "<shininess") != NULL)
                            {
                                sscanf(line, " <shininess value = \"%f\"", &shininess);
                            }
                        }
                        // Adiciona o modelo com a transformação acumulada
                        addModelFile(modelName, currentTransform, transformOrder, transformOrderCount,
                                     diffuse, ambient, specular, emissive, shininess, fullPathTextureFile);
                    }
                }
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
                camRadius = sqrt((camPos[0]) * (camPos[0]) +
                                 (camPos[1]) * (camPos[1]) +
                                 (camPos[2]) * (camPos[2]));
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
        // Processamento do bloco de luzes
        else if (strstr(line, "<lights") != NULL)
        {
            // Enquanto não se encontrar o fim do bloco de luzes
            while (fgets(line, sizeof(line), f))
            {
                comment = strstr(line, "<!--");
                if (comment != NULL)
                    *comment = '\0';
                if (strlen(line) == 0 || strspn(line, " \t\n") == strlen(line))
                    continue;
                if (strstr(line, "</lights>") != NULL)
                    break;
                if (strstr(line, "<light") != NULL)
                {
                    char type[32] = "";
                    int n = sscanf(line, " <light type = \"%31[^\"]\"", type);
                    if (n == 1)
                    {
                        Light light;
                        strncpy(light.type, type, sizeof(light.type) - 1);
                        light.type[sizeof(light.type) - 1] = '\0';
                        char temp[100];
                        // Caso seja uma luz point
                        if (strcmp(type, "point") == 0)
                        {
                            sscanf(line, " <light type = \"%31[^\"]\" posx = \"%f\" posy = \"%f\" posz = \"%f\"",
                                   temp, &light.posX, &light.posY, &light.posZ);
                        }
                        // Caso seja uma luz directional
                        else if (strcmp(type, "directional") == 0)
                        {
                            sscanf(line, " <light type = \"%31[^\"]\" dirx = \"%f\" diry = \"%f\" dirz = \"%f\"",
                                   temp, &light.dirX, &light.dirY, &light.dirZ);
                        }
                        // Caso seja uma luz spot
                        else if (strcmp(type, "spot") == 0)
                        {
                            sscanf(line, " <light type = \"%31[^\"]\" posx = \"%f\" posy = \"%f\" posz = \"%f\" dirx = \"%f\" diry = \"%f\" dirz = \"%f\" cutoff = \"%f\"",
                                   temp, &light.posX, &light.posY, &light.posZ,
                                   &light.dirX, &light.dirY, &light.dirZ, &light.cutoff);
                        }
                        globalLights.push_back(light);
                    }
                }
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