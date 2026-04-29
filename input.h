#ifndef input
#define input

typedef struct{ //'F' = False; 'T' = True
    char exit; char defaultInputDir; char defaultOutputDir; char singleFile;
} Options;

typedef struct {
    int nSamples;
    char fileDir[256];
    char outputDir[256];
    Options options;

} Inputs;

Inputs getInput();

#endif