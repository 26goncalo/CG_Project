#ifndef CONFIG_H
#define CONFIG_H

#ifdef __cplusplus
extern "C"
{
#endif

    // Lê o arquivo de configuração XML e atualiza variáveis globais
    void parseConfigFile(const char *filename);

    // Variáveis de janela e projeção
    extern int windowWidth;
    extern int windowHeight;
    extern float camFov, camNear, camFar;

#ifdef __cplusplus
}
#endif

#endif // CONFIG_H
