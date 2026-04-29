#ifndef input
#define input

#define KEY_INSTERT 82
#define KEY_END 79
#define KEY_DOWN 80

typedef struct {
    int nSamples;
    char fileDir[350];
    char outputDir[350];

} Inputs;

Inputs getInput();

#endif