#include <math.h>
#include <GL/glew.h>
#include <GL/glut.h>
#include <string.h>


#include "new_translation_rotation.h"
#include "config.h"
#include "model.h"
#include <stdio.h>


void buildRotMatrix(float *x, float *y, float *z, float *m) {
	m[0] = x[0]; m[1] = x[1]; m[2] = x[2]; m[3] = 0;
	m[4] = y[0]; m[5] = y[1]; m[6] = y[2]; m[7] = 0;
	m[8] = z[0]; m[9] = z[1]; m[10] = z[2]; m[11] = 0;
	m[12] = 0; m[13] = 0; m[14] = 0; m[15] = 1;
}

void cross(float *a, float *b, float *res) {
	res[0] = a[1]*b[2] - a[2]*b[1];
	res[1] = a[2]*b[0] - a[0]*b[2];
	res[2] = a[0]*b[1] - a[1]*b[0];
}

void normalize(float *a) {
	float l = sqrt(a[0]*a[0] + a[1] * a[1] + a[2] * a[2]);
	a[0] = a[0]/l;
	a[1] = a[1]/l;
	a[2] = a[2]/l;
}

void multMatrixVector(float *m, float *v, float *res) {
	for (int j = 0; j < 4; ++j) {
		res[j] = 0;
		for (int k = 0; k < 4; ++k) {
			res[j] += v[k] * m[j * 4 + k];
		}
	}
}

// Calcula o ponto da curva de Catmull-Rom e a sua derivada (para alinhar)
void getCatmullRomPoint(float t, float *p0, float *p1, float *p2, float *p3, float *pos, float *deriv) {
    float m[4][4] = {
        { -0.5f,  1.5f, -1.5f,  0.5f },
        {  1.0f, -2.5f,  2.0f, -0.5f },
        { -0.5f,  0.0f,  0.5f,  0.0f },
        {  0.0f,  1.0f,  0.0f,  0.0f }
    };

    float tt[4] = { t*t*t, t*t, t, 1 };
    float td[4] = { 3*t*t, 2*t, 1, 0 };

    for (int i = 0; i < 3; i++) {
        float pp[4] = { p0[i], p1[i], p2[i], p3[i] };
        float aux[4];
        multMatrixVector((float*)m, pp, aux);
        pos[i] = tt[0] * aux[0] + tt[1] * aux[1] + tt[2] * aux[2] + tt[3] * aux[3];
        deriv[i] = td[0] * aux[0] + td[1] * aux[1] + td[2] * aux[2] + td[3] * aux[3];
    }
}

void getGlobalCatmullRomPoint(float gt, int numPoints, float points[][3], float *pos, float *deriv) {
    float t = gt * numPoints;
    int index = floor(t);
    t = t - index;

    int indices[4];
    indices[0] = (index + numPoints - 1) % numPoints;
    indices[1] = (indices[0] + 1) % numPoints;
    indices[2] = (indices[1] + 1) % numPoints;
    indices[3] = (indices[2] + 1) % numPoints;

    getCatmullRomPoint(t, points[indices[0]], points[indices[1]], points[indices[2]], points[indices[3]], pos, deriv);
}

// Função para desenhar a órbita baseada em Catmull-Rom
void renderCatmullRomCurve(TranslationAnimated* ta, int idx) {
    const int npoints = 100;  // Número de pontos para discretizar a curva

    // Cria o VBO com os vértices da Catmull-Rom
    GLuint vbo = createCatmullVBO(ta, idx, npoints);

    // Configura a cor desejada para a curva
    glColor3f(1.0f, 1.0f, 1.0f);

    // Liga o VBO e configura o array de vértices
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, 0);

    // Desenha a curva como uma linha fechada
    glDrawArrays(GL_LINE_LOOP, 0, npoints);

    glDisableClientState(GL_VERTEX_ARRAY);
    // glDeleteBuffers(1, &vbo);
}

// Aplica a translação animada (com ou sem alinhamento) para a animação com índice 'idx'
void applyAnimatedTranslation(TranslationAnimated* ta, int idx, float color[3]) {
    glColor3f(color[0], color[1], color[2]);
    int elapsedTime = glutGet(GLUT_ELAPSED_TIME);
    float totalTime = ta->time[idx];
    int nPoints = ta->numPoints[idx];

    if (nPoints < 4) {
        fprintf(stderr, "[ERRO] Animação de translação requer pelo menos 4 pontos. Apenas %d fornecidos.\n", nPoints);
        exit(EXIT_FAILURE);
    }
    

    // Calcula a fração de tempo decorrido na animação atual
    float gt = fmod(elapsedTime / 1000.0f, totalTime) / totalTime;
    float tGlobal = gt * nPoints;
    int index = (int) floor(tGlobal);
    float t = tGlobal - index;

    // Seleciona os 4 pontos para o segmento da Catmull-Rom (a curva é periódica)
    int indices[4];
    indices[0] = (index + nPoints - 1) % nPoints;
    indices[1] = (indices[0] + 1) % nPoints;
    indices[2] = (indices[1] + 1) % nPoints;
    indices[3] = (indices[2] + 1) % nPoints;

    float pos[3], deriv[3];
    getCatmullRomPoint(t, 
        ta->points[idx][indices[0]], 
        ta->points[idx][indices[1]], 
        ta->points[idx][indices[2]], 
        ta->points[idx][indices[3]], 
        pos, deriv);


    // Se o alinhamento estiver activo, calcular a orientação com base na derivada
    if (ta->align[idx]) {
        float x[3], y[3] = {0, 1, 0}, z[3], m[16];
        memcpy(x, deriv, sizeof(float)*3);
        cross(x, y, z);
        cross(z, x, y);
        normalize(x);
        normalize(y);
        normalize(z);
        buildRotMatrix(x, y, z, m);
        glTranslatef(pos[0], pos[1], pos[2]);
        glMultMatrixf(m);
    }

    else{
        glTranslatef(pos[0], pos[1], pos[2]);
    }
}




void applyAnimatedRotation(RotationTime* rt, int idx) {
    // Obtém o tempo decorrido desde o início
    int elapsedTime = glutGet(GLUT_ELAPSED_TIME); // Tempo em milissegundos
    float rotationTime = rt->values[idx][0];  // Tempo total para 1 rotação completa (360º)
    int nRotations = rt->count;  // Número de rotações no total (count de rotações)

    if (nRotations < 1) return;  // Verifica se há rotações suficientes

    // Calcula a fração do tempo decorrido (normalizado entre 0 e 1)
    float gt = fmod(elapsedTime / 1000.0f, rotationTime) / rotationTime;  // Tempo normalizado entre 0 e 1
    float rotationIndex = gt * nRotations;  // Determina o progresso ao longo das rotações

    // O ângulo de rotação (360º para uma rotação completa)
    float angle = 360.0f * rotationIndex;  // O ângulo de rotação baseado no tempo (0 a 360 graus)

    // Calcula o eixo de rotação (x, y, z) do vetor armazenado em values
    float x = rt->values[idx][1];  // Eixo X da rotação
    float y = rt->values[idx][2];  // Eixo Y da rotação
    float z = rt->values[idx][3];  // Eixo Z da rotação

    // Aplica a rotação no OpenGL com base no ângulo calculado
    glRotatef(angle, x, y, z);  // Aplica a rotação com base no progresso do tempo
}
