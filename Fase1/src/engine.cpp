#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glew.h>
#include <GL/glut.h>
#endif

#define _USE_MATH_DEFINES
#include <math.h>
#include <vector>
#include <string>

int windowWidth, windowHeight;
float camFov, camNear, camFar;

float posX = 0.0f, posZ = 0.0f;
float rotationAngle = 0.0f;
float rotationAngleX = 0.0f;

float camRadius = 5.0f;                       // Raio da câmera
float camTheta = M_PI / 4, camPhi = M_PI / 4; // Ângulos esféricos
float camX, camY, camZ;                       // Posição da câmera

float camPos[3];
float camLookAt[3];
float camUp[3];

void updateCameraPosition()
{
    camX = camRadius * sin(camTheta) * sin(camPhi);
    camY = camRadius * cos(camPhi);
    camZ = camRadius * cos(camTheta) * sin(camPhi);

    camPos[0] = camX;
    camPos[1] = camY;
    camPos[2] = camZ;
}

std::vector<std::string> modelFiles; // Vetor para armazenar os nomes dos modelos

// Variáveis globais para o VBO do modelo
std::vector<GLuint> modelVBOs;
std::vector<int> modelVertexCounts;

// Função para manipulação da figura (teclas normais)
void keyboard(unsigned char key, int x, int y)
{
    float angleStep = 0.1f;

    switch (key)
    {
    case 'w': // Move a figura para frente (ou aproxima a figura)
        posZ -= 0.1f;
        break;
    case 's': // Move a figura para trás (ou afasta a figura)
        posZ += 0.1f;
        break;
    case 'a': // Move a figura para a esquerda
        posX -= 0.1f;
        break;
    case 'd': // Move a figura para a direita
        posX += 0.1f;
        break;
    case 'q': // Rotaciona a figura para a esquerda (em torno do eixo Y)
        rotationAngle -= 5.0f;
        break;
    case 'e': // Rotaciona a figura para a direita (em torno do eixo Y)
        rotationAngle += 5.0f;
        break;
    case 'r': // Rotaciona a figura para cima (eixo X)
        rotationAngleX -= 5.0f;
        break;
    case 'f': // Rotaciona a figura para baixo (eixo X)
        rotationAngleX += 5.0f;
        break;
    default:
        break;
    }
    glutPostRedisplay();
}

// Função para manipulação da câmera (teclas especiais - arrow keys)
void processSpecialKeys(int key, int xx, int yy)
{
    float angleStep = 0.1f;

    switch (key)
    {
    case GLUT_KEY_LEFT:
        camTheta -= angleStep; // Rotaciona horizontalmente para a esquerda
        break;
    case GLUT_KEY_RIGHT:
        camTheta += angleStep; // Rotaciona horizontalmente para a direita
        break;
    case GLUT_KEY_UP:
        // Aumenta o ângulo vertical (camPhi), mas impede ultrapassar o limite superior
        if (camPhi - angleStep > 0) // supondo que 0 é o máximo para "olhar para cima"
            camPhi -= angleStep;
        break;
    case GLUT_KEY_DOWN:
        // Diminui o ângulo vertical (camPhi), mas impede ultrapassar o limite inferior
        if (camPhi + angleStep < M_PI) // supondo que M_PI é o máximo para "olhar para baixo"
            camPhi += angleStep;
        break;
    default:
        break;
    }

    updateCameraPosition();
    glutPostRedisplay();
}

// Função que lê o arquivo de configuração XML
void parseConfigFile(const char *filename)
{
    char filePath[256];
    sprintf(filePath, "../../tests/%s", filename); // caminho relativo ao executável
    FILE *f = fopen(filePath, "r");
    if (!f)
    {
        printf("Arquivo .xml não encontrado\n");
        return;
    }
    char line[256];
    while (fgets(line, sizeof(line), f))
    {
        // Verifica a tag <window>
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
                // Guarda os valores lidos no array camPos
                camPos[0] = x;
                camPos[1] = y;
                camPos[2] = z;

                // Calcula as coordenadas esféricas a partir dos valores lidos
                camRadius = sqrt(x * x + y * y + z * z);
                if (camRadius > 0)
                {
                    camPhi = acos(y / camRadius); // camPhi: ângulo entre o vetor e o eixo Y
                    camTheta = atan2(x, z);       // camTheta: ângulo no plano XZ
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
        // Tag <model file="...">
        else if (strstr(line, "<model") != NULL)
        {
            char modelName[256];
            if (sscanf(line, " <model file=\"%255[^\"]\"", modelName) == 1)
            {
                modelFiles.push_back(std::string(modelName));
            }
        }
    }
    fclose(f);
}

/*---------------------------------------------------------------
 Estruturas e funções para leitura do modelo (.3d) e criação do VBO
---------------------------------------------------------------*/

typedef struct
{
    float x, y, z;
} Vertex3d;

typedef struct
{
    float *vertices; // Array de floats (3 por vértice)
    int floatCount;  // Total de floats armazenados
    int capacity;    // Capacidade atual do array
} ModelData;

void initModelData(ModelData *model)
{
    model->vertices = NULL;
    model->floatCount = 0;
    model->capacity = 0;
}

// Adiciona um vértice (3 floats) ao ModelData, realocando memória se necessário
void addModelVertex(ModelData *model, float x, float y, float z)
{
    if (model->floatCount + 3 > model->capacity)
    {
        if (model->capacity == 0)
            model->capacity = 256;
        else
            model->capacity *= 2;
        float *newVertices = (float *)realloc(model->vertices, model->capacity * sizeof(float));
        if (!newVertices)
        {
            fprintf(stderr, "Erro: Falha ao realocar memória\n");
            exit(1);
        }
        model->vertices = newVertices;
    }
    model->vertices[model->floatCount++] = x;
    model->vertices[model->floatCount++] = y;
    model->vertices[model->floatCount++] = z;
}

// Lê o arquivo .3d, para processar as linhas "v" e "f" e gera um array de vértices triangulados
ModelData readModelFromFile(const char *filename)
{
    char filePath[256];
    sprintf(filePath, "../../models/%s", filename);
    FILE *f = fopen(filePath, "r");
    if (!f)
    {
        fprintf(stderr, "Não foi possível abrir o arquivo %s\n", filename);
        exit(1);
    }

    Vertex3d *fileVertices = NULL;
    int vertexCount = 0, vertexCapacity = 0;

    ModelData modelData;
    initModelData(&modelData);

    char line[256];
    while (fgets(line, sizeof(line), f))
    {
        if (line[0] == '#') // ignora linha que diz 'vértices' e 'faces'
            continue;
        // Linha de vértice: "v x y z"
        if (line[0] == 'v' /*&& (line[1] == ' ' || line[1] == '\t')*/)
        {
            float x, y, z;
            if (sscanf(line, "v %f %f %f", &x, &y, &z) == 3)
            {
                if (vertexCount >= vertexCapacity)
                {
                    if (vertexCapacity == 0)
                        vertexCapacity = 128;
                    else
                        vertexCapacity *= 2;
                    // Realoca memória para o vertex array
                    fileVertices = (Vertex3d *)realloc(fileVertices, vertexCapacity * sizeof(Vertex3d));
                    if (!fileVertices)
                    {
                        fprintf(stderr, "Erro ao alocar memória\n");
                        exit(1);
                    }
                }
                fileVertices[vertexCount].x = x;
                fileVertices[vertexCount].y = y;
                fileVertices[vertexCount].z = z;
                vertexCount++;
            }
        }
        // Linha da face: "f i j k ..."
        else if (line[0] == 'f')
        {
            // Usa strtok para separar os tokens da linha
            char *token = strtok(line, " \t\n");
            // O primeiro token é a letra "f"
            int indices[64]; // define um tamanho máximo (aumente se necessário)
            int count = 0;
            // Processa os índices restantes
            while ((token = strtok(NULL, " \t\n")) != NULL)
            {
                indices[count++] = atoi(token);
            }
            // Se a face tiver menos de 3 vértices, ignora
            if (count < 3)
                continue;
            // Triangula a face: para uma face com N vértices, gera (N-2) triângulos
            // Triângulo: (indices[0], indices[i], indices[i+1])
            // Se for um quadrilátero, use uma triangulação alternativa
            if (count == 4)
            {
                // Em vez de usar (v0,v1,v2) e (v0,v2,v3),
                // vamos gerar os triângulos (v0, v1, v3) e (v1, v2, v3)
                // Triângulo 1: (v0, v1, v3)
                addModelVertex(&modelData, fileVertices[indices[0]].x,
                               fileVertices[indices[0]].y,
                               fileVertices[indices[0]].z);
                // printf("v %e %e %e\n", fileVertices[indices[0]].x, fileVertices[indices[0]].y, fileVertices[indices[0]].z);
                addModelVertex(&modelData, fileVertices[indices[1]].x,
                               fileVertices[indices[1]].y,
                               fileVertices[indices[1]].z);
                addModelVertex(&modelData, fileVertices[indices[3]].x,
                               fileVertices[indices[3]].y,
                               fileVertices[indices[3]].z);

                // Triângulo 2: (v1, v2, v3)
                addModelVertex(&modelData, fileVertices[indices[1]].x,
                               fileVertices[indices[1]].y,
                               fileVertices[indices[1]].z);
                addModelVertex(&modelData, fileVertices[indices[2]].x,
                               fileVertices[indices[2]].y,
                               fileVertices[indices[2]].z);
                addModelVertex(&modelData, fileVertices[indices[3]].x,
                               fileVertices[indices[3]].y,
                               fileVertices[indices[3]].z);
            }
            else // Para faces com mais de 4 vértices, utiliza a triangulação padrão (fan)
            {
                for (int i = 1; i < count - 1; i++)
                {
                    addModelVertex(&modelData,
                                   fileVertices[indices[0]].x,
                                   fileVertices[indices[0]].y,
                                   fileVertices[indices[0]].z);
                    addModelVertex(&modelData,
                                   fileVertices[indices[i]].x,
                                   fileVertices[indices[i]].y,
                                   fileVertices[indices[i]].z);
                    addModelVertex(&modelData,
                                   fileVertices[indices[i + 1]].x,
                                   fileVertices[indices[i + 1]].y,
                                   fileVertices[indices[i + 1]].z);
                }
            }
        }
    }
    fclose(f);
    free(fileVertices);
    return modelData;
}

// Cria um VBO no OpenGL usando os dados contidos em modelData
GLuint createModelVBO(ModelData modelData, int *vertexCountOut)
{
    GLuint vbo;
    int vertexCount = modelData.floatCount / 3;
    *vertexCountOut = vertexCount;

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    glBufferData(GL_ARRAY_BUFFER, modelData.floatCount * sizeof(float), modelData.vertices, GL_STATIC_DRAW);

    free(modelData.vertices);
    return vbo;
}

// Lê o arquivo .3d e cria o VBO do modelo
void loadModel(const char *filename)
{
    ModelData model = readModelFromFile(filename);
    int vertexCount;
    GLuint vbo = createModelVBO(model, &vertexCount);
    // Adiciona o novo VBO e seu vertexCount aos vetores
    modelVBOs.push_back(vbo);
    modelVertexCounts.push_back(vertexCount);
}

void drawModel(GLuint vbo, int vertexCount)
{
    glPushMatrix();
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, 0);
    glColor3f(1.0f, 1.0f, 1.0f); // desenha em branco
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glDisableClientState(GL_VERTEX_ARRAY);
    glPopMatrix();
}

void renderScene(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    updateCameraPosition();
    gluLookAt(camPos[0], camPos[1], camPos[2],
              camLookAt[0], camLookAt[1], camLookAt[2],
              camUp[0], camUp[1], camUp[2]);

    glBegin(GL_LINES);
    // X axis in red
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-100.0f, 0.0f, 0.0f);
    glVertex3f(100.0f, 0.0f, 0.0f);
    // Y Axis in Green
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, -100.0f, 0.0f);
    glVertex3f(0.0f, 100.0f, 0.0f);
    // Z Axis in Blue
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, -100.0f);
    glVertex3f(0.0f, 0.0f, 100.0f);
    glEnd();

    glTranslatef(posX, 0.0f, posZ);
    glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);
    glRotatef(rotationAngleX, 1.0f, 0.0f, 0.0f);

    for (size_t i = 0; i < modelVBOs.size(); i++)
    {
        drawModel(modelVBOs[i], modelVertexCounts[i]);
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

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        printf("Uso: %s <arquivo_config.xml>\n", argv[0]);
        exit(1);
    }

    // Lê as configurações do arquivo XML passado como argumento
    parseConfigFile(argv[1]);

    // Inicializa o GLUT e a janela
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("CG Engine");

    glewInit();

    // Registra callbacks
    glutDisplayFunc(renderScene);
    glutReshapeFunc(changeSize);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(processSpecialKeys);

    // Configurações do OpenGL
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glPolygonMode(GL_FRONT, GL_LINE);

    for (const std::string &model : modelFiles)
    {
        printf("%s\n", model.c_str());
        loadModel(model.c_str());
    }

    // Entra no loop principal do GLUT
    glutMainLoop();
    return 1;
}