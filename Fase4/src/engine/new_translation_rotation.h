#ifndef NEW_TRANSLATION_ROTATION
#define NEW_TRANSLATION_ROTATION

#ifdef __cplusplus
extern "C" {
#endif

#include <GL/glut.h>
#include "config.h"

void buildRotMatrix(float *x, float *y, float *z, float *m);

void cross(float *a, float *b, float *res);

void normalize(float *a);

void multMatrixVector(float *m, float *v, float *res);

void getCatmullRomPoint(float t, 
                        float *p0, float *p1, float *p2, float *p3, 
                        float *pos, float *deriv);

void getGlobalCatmullRomPoint(float gt, int numPoints, float points[][3], float *pos, float *deriv);

void renderCatmullRomCurve(GLuint vboCurves, int vertexCountCurves);

void applyAnimatedTranslation(TranslationAnimated *ta, int idx, float color[3]);

void applyAnimatedRotation(RotationTime* rt, int idx);

#ifdef __cplusplus
}
#endif

#endif // NEW_TRANSLATION_ROTATION
