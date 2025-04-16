#ifndef CONFIG_H
#define CONFIG_H

#define MAX_TRANSFORMS 100
#define MAX_POINTS_PER_ANIMATION 100

#ifdef __cplusplus
extern "C" {
#endif

enum TransformType {
    TRANS_TRANSLATE_STATIC,
    TRANS_TRANSLATE_ANIMATED,
    TRANS_ROTATE_ANGLE,
    TRANS_ROTATE_TIME,
    TRANS_SCALE
};

// Ordem das transformações
extern TransformType transformOrder[MAX_TRANSFORMS];
extern int transformOrderCount;

typedef struct {
    int count;
    float values[MAX_TRANSFORMS][3];  // x, y, z
} TranslationStatic, ScaleList;

typedef struct {
    int count;
    float time[MAX_TRANSFORMS];
    bool align[MAX_TRANSFORMS];
    int numPoints[MAX_TRANSFORMS];
    float points[MAX_TRANSFORMS][MAX_POINTS_PER_ANIMATION][3]; // ponto[x,y,z]
} TranslationAnimated;

typedef struct {
    int count;
    float values[MAX_TRANSFORMS][4];  // angle/time, x, y, z
} RotationAngle, RotationTime;

typedef struct {
    TranslationStatic static_translations;
    TranslationAnimated animated_translations;
    RotationAngle rotationsAngle;
    RotationTime rotationsTime;
    ScaleList scales;
} Transform;

typedef struct {
    char type[32];
    float posX, posY, posZ;
    float dirX, dirY, dirZ;
    float cutoff;
} Light;

void parseConfigFile(const char *filename);

extern int windowWidth;
extern int windowHeight;
extern float camFov;
extern float camNear;
extern float camFar;
extern float camRadius;

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include <vector>
#include <string>
extern std::vector<Light> globalLights;
#endif

#endif // CONFIG_H