#include <stdio.h>
#include <stdlib.h>
#include "config.h"
#include "camera.h"
#include "input.h"
#include "model.h"
#include "render.h"
#include <GL/glew.h>
#include <GL/glut.h>
#include <vector>
#include <string>

// Variáveis globais para transformar a figura
float posX = 0.0f, posZ = 0.0f;
float rotationAngle = 0.0f;
float rotationAngleX = 0.0f;

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        printf("Uso: %s <arquivo_config.xml>\n", argv[0]);
        exit(1);
    }

    // Lê as configurações do arquivo XML
    parseConfigFile(argv[1]);

    // Inicializa o GLUT e cria a janela
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("CG Engine");

    glewInit();

    // Registra callbacks do GLUT
    glutDisplayFunc(renderScene);
    glutReshapeFunc(changeSize);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(processSpecialKeys);

    // Configurações do OpenGL
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glPolygonMode(GL_FRONT, GL_LINE);

    // Carrega os modelos especificados no arquivo de configuração
    for (size_t i = 0; i < modelFiles.size(); i++)
    {
        printf("Carregando modelo: %s\n", modelFiles[i].c_str());
        loadModel(modelFiles[i].c_str());
    }

    glutMainLoop();
    return 0;
}
