#include <stdio.h>
#include <stdlib.h>
#include "config.h"
#include "camera.h"
#include "input.h"
#include "model.h"
#include "render.h"
#include <GL/glew.h>
#include <GL/glut.h>
#include <IL/il.h>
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
        printf("Uso: %s <ficheiro_config.xml>\n", argv[0]);
        exit(1);
    }

    // Lê as configurações do ficheiro XML
    parseConfigFile(argv[1]);

    // Inicializa o GLUT e cria a janela
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("CG Engine");

    // Regista callbacks do GLUT
    glutDisplayFunc(renderScene);
    glutIdleFunc(renderScene);
    glutReshapeFunc(changeSize);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(processSpecialKeys);

    
    #ifndef __APPLE__	
    // init GLEW
    glewInit();
    #endif	
    
    // Configurações do OpenGL
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glEnable(GL_LIGHTING);
    for (size_t i = 0; i < globalLights.size(); i++) {
        GLenum lightID = GL_LIGHT0 + i;
        glEnable(lightID);
    }
    // glEnable(GL_NORMALIZE);
    glEnable(GL_RESCALE_NORMAL);
    float amb[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, amb);

	ilInit();
    ilEnable(IL_ORIGIN_SET);
    ilOriginFunc(IL_ORIGIN_LOWER_LEFT);
    glEnable(GL_TEXTURE_2D);
      
    // Carrega os modelos especificados no ficheiro de configuração
    for (size_t i = 0; i < globalModelData.size(); i++)
    {
        loadModel(&globalModelData[i]);
    }

    glutMainLoop();
    return 0;
}