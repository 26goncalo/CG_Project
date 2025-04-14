#ifndef CONFIG_H
#define CONFIG_H

#ifdef __cplusplus
extern "C"
{
#endif

    #define MAX_TRANSFORMS 100
    #define MAX_POINTS_PER_ANIMATION 100

    enum TransformType {
        TRANS_TRANSLATE_STATIC,
        TRANS_TRANSLATE_ANIMATED,
        TRANS_ROTATE_ANGLE,
        TRANS_ROTATE_TIME,
        TRANS_SCALE
    };
    extern TransformType transformOrder[MAX_TRANSFORMS];
    extern int transformOrderCount;
    

    typedef struct
    {
        int count;
        float values[MAX_TRANSFORMS][3]; // Cada transformação tem x, y, z
    } TranslationStatic, ScaleList;

    typedef struct {
        int count;
        float time[MAX_TRANSFORMS];
        bool align[MAX_TRANSFORMS];
        int numPoints[MAX_TRANSFORMS];
        float points[MAX_TRANSFORMS][MAX_POINTS_PER_ANIMATION][3]; // [transform][ponto][x,y,z]
    } TranslationAnimated;

    typedef struct
    {
        int count;
        float values[MAX_TRANSFORMS][4]; // Cada rotação tem angle, x, y, z    OU    time, x, y, z 
    } RotationAngle, RotationTime;

    typedef struct
    {
        TranslationStatic static_translations;
        TranslationAnimated animated_translations;
        RotationAngle rotationsAngle;
        RotationTime rotationsTime;
        ScaleList scales;
    } Transform;

    typedef struct
    {
        char type[32];
        float posX, posY, posZ; 
        float dirX, dirY, dirZ;
        float cutoff;       
    } Light;

    // Lê o arquivo de configuração XML e atualiza variáveis globais
    void parseConfigFile(const char *filename);

    // Variáveis de janela e projeção
    extern int windowWidth;
    extern int windowHeight;
    extern float camFov, camNear, camFar;
    extern float camRadius;

#ifdef __cplusplus
}
#endif

#endif // CONFIG_H
