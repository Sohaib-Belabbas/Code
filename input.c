#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <math.h>
#include <conio.h> //Character reading library for windows.

#include "input.h"


Inputs getInput() {
    //Default values
    int nSamples = 1000;
    char fileDir[256] = "power_quality_log";
    char outputDir[256] = "power_quality_log_Output";
    char singleFile;
    char defaultDir;
    char defaultOutputDir;
    //------------------------------------------------------------------------
    //Keyboard press:
    printf("To analyse a csv file, press the key of your choosing:\n");
    printf("\t 1. Single file.\n");
    printf("\t 2. Every file in a directory.\n");

    printf("\t 0. Exit.");
    
    int exitted = 0;
    while (exitted == 0) {
        int keyPress = _getch();
        if (keyPress == 0 || keyPress == 0xE0) {        //Extended key prefix
            keyPress = _getch();                          //Read the scan code

            if (keyPress == 82) {           //INSERT [0]
                
            } else if (keyPress == 79) {    //END [1]
                singleFile = 'T';
            } else if (keyPress == 80) {    //ARROW DOWN [2]
                singleFile = 'F';
            } else {                        //Retry
                continue;
            }

        }else {                                         //Normal keys

            if (keyPress == 48) {           //[0]

            } else if (keyPress == 49) {    //[1]
                singleFile = 'T';
            } else if (keyPress == 50) {    //[2]
                singleFile = 'F';
            } else {                        //Retry
                continue;
            } 

        }

    }


    Inputs inputs = {nSamples, fileDir, outputDir};

    return inputs;
    
}