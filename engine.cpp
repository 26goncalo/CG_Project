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

int windowWidth, windowHeight;
float camFov, camNear, camFar;

float camPos[3];
float camLookAt[3];
float camUp[3];

// Variáveis globais para o VBO do modelo
GLuint vboModel = 0;
int modelVerticesCount = 0; // total de vértices (já convertidos em triângulos)

// Função simples para ler o arquivo de configuração "config.xml"
void parseConfigFile()
{
    FILE *f = fopen("../config.xml", "r");
    if (!f)
    {
        printf("config.xml não encontrado\n");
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
                camPos[0] = x;
                camPos[1] = y;
                camPos[2] = z;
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

// Lê o arquivo .3d, processar linhas "v" e "f" e gera um array de vértices triangulados
ModelData readModelFromFile(const char *filename)
{
    FILE *f = fopen(filename, "r");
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
            int idx0 = 0, idx1 = 0, idx2 = 0, idx3 = 0;
            // Tenta ler 4 índices: se a face for um quadrilátero
            if (sscanf(line, "f %d %d %d %d", &idx0, &idx1, &idx2, &idx3) == 4)
            {
                // Triangula o quadrilátero em dois triângulos:
                // Triângulo 1: (idx0, idx1, idx2)
                if (idx0 < vertexCount && idx1 < vertexCount && idx2 < vertexCount)
                {
                    addModelVertex(&modelData, fileVertices[idx0].x, fileVertices[idx0].y, fileVertices[idx0].z);
                    addModelVertex(&modelData, fileVertices[idx1].x, fileVertices[idx1].y, fileVertices[idx1].z);
                    addModelVertex(&modelData, fileVertices[idx2].x, fileVertices[idx2].y, fileVertices[idx2].z);
                }
                // Triângulo 2: (idx0, idx2, idx3)
                if (idx0 < vertexCount && idx2 < vertexCount && idx3 < vertexCount)
                {
                    addModelVertex(&modelData, fileVertices[idx0].x, fileVertices[idx0].y, fileVertices[idx0].z);
                    addModelVertex(&modelData, fileVertices[idx2].x, fileVertices[idx2].y, fileVertices[idx2].z);
                    addModelVertex(&modelData, fileVertices[idx3].x, fileVertices[idx3].y, fileVertices[idx3].z);
                }
            }
            // Caso a face seja um triângulo (3 índices)
            else
            {
                if (sscanf(line, "f %d %d %d", &idx0, &idx1, &idx2) == 3)
                {
                    if (idx0 < vertexCount && idx1 < vertexCount && idx2 < vertexCount)
                    {
                        addModelVertex(&modelData, fileVertices[idx0].x, fileVertices[idx0].y, fileVertices[idx0].z);
                        addModelVertex(&modelData, fileVertices[idx1].x, fileVertices[idx1].y, fileVertices[idx1].z);
                        addModelVertex(&modelData, fileVertices[idx2].x, fileVertices[idx2].y, fileVertices[idx2].z);
                    }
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
    vboModel = createModelVBO(model, &modelVerticesCount);
}

void renderScene(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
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

    //--------------------------------------------------------------------------------
    // Ativa e vincula o VBO do modelo
    glBindBuffer(GL_ARRAY_BUFFER, vboModel);
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, 0);

    glColor3f(1.0f, 1.0f, 1.0f); // desenha em branco

    // Desenha os triângulos
    glDrawArrays(GL_TRIANGLES, 0, modelVerticesCount);

    glDisableClientState(GL_VERTEX_ARRAY);
    //--------------------------------------------------------------------------------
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

    // Lê as configurações do arquivo XML
    parseConfigFile();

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

    // Configurações do OpenGL
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glPolygonMode(GL_FRONT, GL_LINE);

    // Carrega o modelo indicado no XML (aqui, "box.3d")
    loadModel("../models/plane.3d");

    // Entra no loop principal do GLUT
    glutMainLoop();
    return 1;
}