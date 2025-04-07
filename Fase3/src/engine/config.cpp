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
                if (strstr(line, "<translate") != NULL && currentTransform.translations.count < MAX_TRANSFORMS)
                {
                    int idx = currentTransform.translations.count;
                    sscanf(line, " <translate x = \"%f\" y = \"%f\" z = \"%f\"",
                           &currentTransform.translations.values[idx][0],
                           &currentTransform.translations.values[idx][1],
                           &currentTransform.translations.values[idx][2]);
                    currentTransform.translations.count++;
                    transformOrder[transformOrderCount++] = TRANS_TRANSLATE;
                }
                // Processa a tag <rotate>
                if (strstr(line, "<rotate") != NULL && currentTransform.rotations.count < MAX_TRANSFORMS)
                {
                    int idx = currentTransform.rotations.count;
                    sscanf(line, " <rotate angle = \"%f\" x = \"%f\" y = \"%f\" z = \"%f\"",
                           &currentTransform.rotations.values[idx][0],
                           &currentTransform.rotations.values[idx][1],
                           &currentTransform.rotations.values[idx][2],
                           &currentTransform.rotations.values[idx][3]);
                    currentTransform.rotations.count++;
                    transformOrder[transformOrderCount++] = TRANS_ROTATE;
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
    // if(strstr(filename, "urban.xml")!=NULL){
    //     Transform rootTransform = {
    //         {0, {{0}}}, // Translates: vazio
    //         {0, {{0}}}, // Rotates: vazio
    //         {0, {{1}}}  // Scales: identidade
    //     };
    //     TransformType transformOrder[MAX_TRANSFORMS];
    //     int transformOrderCount = 0;
    //     createTree(&rootTransform, transformOrder, transformOrderCount);
    // }
    fclose(f);
}



// void createTree(Transform *parentTransform, TransformType transformOrder[MAX_TRANSFORMS], int transformOrderCount) {
//     char line[] =
//         "<group>\n"
//         "  <transform>\n"
//         "    <translate x=\"%f\" y=\"2\" z=\"%f\"/>\n"   //'x' e 'z' vão ser aleatórios
//         "    <scale x=\"0.5\" y=\"2\" z=\"0.5\" />\n"
//         "  </transform>\n"
//         "  <models>\n"
//         "    <model file=\"cylinder.3d\" />\n"
//         "  </models>\n"
//         "</group>\n"
//         "<group>\n"
//         "  <transform>\n"
//         "    <translate x=\"%f\" y=\"4\" z=\"%f\"/>\n"   //'x' e 'z' vão ser aleatórios
//         "    <scale x=\"1.5\" y=\"1.5\" z=\"1.5\" />\n"
//         "  </transform>\n"
//         "  <models>\n"
//         "    <model file=\"sphere.3d\" />\n"
//         "  </models>\n"
//         "</group>";

//     Transform currentTransform = *parentTransform;
//     srand(time(NULL)); // Seed para números aleatórios
//     int numTrees = 50 + rand() % 150; // Gera entre 50 e 199 árvores

//     for(int i = 0; i<numTrees; i++){
//         // Gerar posição aleatória X e Z no intervalo [-48, 48]
//         float x = (rand() % 97) - 48; 
//         float z = (rand() % 97) - 48;

//         // Criar um buffer para armazenar a árvore formatada com valores aleatórios
//         char treeBuffer[1024];
//         snprintf(treeBuffer, sizeof(treeBuffer), line, x, z, x, z);
//         // Processar a árvore gerada
//         char *ptr = treeBuffer; // Reinicia o ponteiro para processar cada nova árvore
//         char buffer[256];
//         while (*ptr) {
//             // Lê uma linha
//             if (sscanf(ptr, "%255[^\n]\n", buffer) != 1) break;

//             // Avança o ponteiro
//             ptr += strlen(buffer) + 1;

//             // Remove espaços em branco no início da linha
//             while (*buffer == ' ' || *buffer == '\t') memmove(buffer, buffer + 1, strlen(buffer));

//             // Processa transformações
//             if (strstr(buffer, "<transform") != NULL) {
//                 while (*ptr) {
//                     if (sscanf(ptr, "%255[^\n]\n", buffer) != 1) break;
//                     ptr += strlen(buffer) + 1;

//                     if (strstr(buffer, "</transform>")) break;

//                     if (strstr(buffer, "<translate") && currentTransform.translations.count < MAX_TRANSFORMS) {
//                         int idx = currentTransform.translations.count;
//                         sscanf(buffer, " <translate x=\"%f\" y=\"%f\" z=\"%f\"",
//                                &currentTransform.translations.values[idx][0],
//                                &currentTransform.translations.values[idx][1],
//                                &currentTransform.translations.values[idx][2]);
//                         currentTransform.translations.count++;
//                         transformOrder[transformOrderCount++] = TRANS_TRANSLATE;
//                     }

//                     if (strstr(buffer, "<rotate") && currentTransform.rotations.count < MAX_TRANSFORMS) {
//                         int idx = currentTransform.rotations.count;
//                         sscanf(buffer, " <rotate angle=\"%f\" x=\"%f\" y=\"%f\" z=\"%f\"",
//                                &currentTransform.rotations.values[idx][0],
//                                &currentTransform.rotations.values[idx][1],
//                                &currentTransform.rotations.values[idx][2],
//                                &currentTransform.rotations.values[idx][3]);
//                         currentTransform.rotations.count++;
//                         transformOrder[transformOrderCount++] = TRANS_ROTATE;
//                     }

//                     if (strstr(buffer, "<scale") && currentTransform.scales.count < MAX_TRANSFORMS) {
//                         int idx = currentTransform.scales.count;
//                         sscanf(buffer, " <scale x=\"%f\" y=\"%f\" z=\"%f\"",
//                                &currentTransform.scales.values[idx][0],
//                                &currentTransform.scales.values[idx][1],
//                                &currentTransform.scales.values[idx][2]);
//                         currentTransform.scales.count++;
//                         transformOrder[transformOrderCount++] = TRANS_SCALE;
//                     }
//                 }
//             }

//             // Processa modelos
//             else if (strstr(buffer, "<models")) {
//                 while (*ptr) {
//                     if (sscanf(ptr, "%255[^\n]\n", buffer) != 1) break;
//                     ptr += strlen(buffer) + 1;

//                     if (strstr(buffer, "</models>")) break;

//                     if (strstr(buffer, "<model")) {
//                         char modelName[256];
//                         if (sscanf(buffer, " <model file=\"%255[^\"]\"", modelName) == 1) {
//                             ModelData md;
//                             initModelData(&md);
//                             strncpy(md.modelFile, modelName, 255);
//                             md.modelFile[255] = '\0';
//                             md.transform = currentTransform;
//                             md.transformOrderCount = transformOrderCount;
//                             for (int i = 0; i < transformOrderCount; i++) {
//                                 md.transformOrder[i] = transformOrder[i];
//                             }
//                             addModelFile(modelName, currentTransform, transformOrder, transformOrderCount);
//                         }
//                     }
//                 }
//             }

//             // Se encontrar o fim do grupo, retorna
//             else if (strstr(line, "</group>") != NULL)
//             {
//                 currentTransform = {
//                     {0, {{0}}}, // Translates: vazio
//                     {0, {{0}}}, // Rotates: vazio
//                     {0, {{1}}}  // Scales: identidade
//                 };
//                 transformOrder = new TransformType;
//                 transformOrderCount = 0;
//             }
//         }
//     }
// }
