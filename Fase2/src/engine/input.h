#ifndef INPUT_H
#define INPUT_H

#ifdef __cplusplus
extern "C"
{
#endif
    extern float scaleFactor;

    // Funções de tratamento de entrada
    void keyboard(unsigned char key, int x, int y);
    void processSpecialKeys(int key, int xx, int yy);

#ifdef __cplusplus
}
#endif

#endif // INPUT_H
