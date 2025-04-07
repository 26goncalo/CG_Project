#ifndef CONFIG_H
#define CONFIG_H

#ifdef __cplusplus
extern "C"
{
#endif

    #define MAX_TRANSFORMS 100

    enum TransformType {
        TRANS_TRANSLATE,
        TRANS_ROTATE,
        TRANS_SCALE
    };
    extern TransformType transformOrder[MAX_TRANSFORMS];
    extern int transformOrderCount;
    

    typedef struct
    {
        int count;
        float values[MAX_TRANSFORMS][3]; // Cada transformação tem x, y, z
    } TranslationList, ScaleList;

    typedef struct
    {
        int count;
        float values[MAX_TRANSFORMS][4]; // Cada rotação tem angle, x, y, z
    } RotationList;

    typedef struct
    {
        TranslationList translations;
        RotationList rotations;
        ScaleList scales;
    } Transform;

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
