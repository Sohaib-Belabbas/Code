#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <math.h>
#include <conio.h> //Character reading library for windows.

#include "input.h"

int checkDirectroy(char fileDir[350], char type[]) {
    char tempFileDir[350];
    strcpy(tempFileDir, fileDir);
    
    if (type == "w") {
        strcat(tempFileDir, "\\power_quality_log_check.txt");
    } else {
        strcat(tempFileDir, ".csv");
    }   

    FILE *file = fopen(tempFileDir, type);

    if (file == NULL) {
        fclose(file); 
        return 1;
    } else {
        fclose(file); 
        return 0;
    }
}


Inputs getInput() {
    //Default values
    int nSamples = 1000;
    char fileDir[350];
    char outputDir[350];

    char defaultInputDir;   //'F' = False; 'T' = True
    char defaultOutputDir;
    //------------------------------------------------------------------------
    //Keyboard press:
    printf("==============================================================\n");
    printf("\n");
    printf("Press the key of your choosing to analyse a Power .csv file..\n");
    printf("\n");
    printf("==============================================================\n");
    printf("   [1] Default input directory.\n");
    printf("   [2] Custom input directory.\n");

    printf("   [0] Exit.\n");
    
    while (1) {
        int keyPress = _getch();
        if (keyPress == 0 || keyPress == 0xE0) {        //Extended key prefix
            keyPress = _getch();                          
        }
            if (keyPress == '0' || keyPress == KEY_INSTERT) {exit(EXIT_SUCCESS);}
            else if (keyPress == '1' || keyPress == KEY_END) {defaultInputDir = 'T'; break;}
            else if (keyPress == '2' || keyPress == KEY_DOWN) {defaultInputDir = 'F'; break;}
            else {continue;}                           //Retry
    }

    printf("=========================================\n");
    printf("   [1] Default output directory.\n");
    printf("   [2] Custom output directory.\n");
    
    printf("   [0] Exit.\n");
    
    while (1) {
        int keyPress = _getch();
        if (keyPress == 0 || keyPress == 0xE0) {        //Extended key prefix
            keyPress = _getch();                          
        }
            if (keyPress == '0' || keyPress == KEY_INSTERT) {exit(EXIT_SUCCESS);}
            else if (keyPress == '1' || keyPress == KEY_END) {defaultOutputDir = 'T'; break;}
            else if (keyPress == '2' || keyPress == KEY_DOWN) {defaultOutputDir = 'F'; break;}
            else {continue;}                           //Retry
    }

    printf("=========================================\n");
    printf("   [1] Default number of samples to scan (1,000).\n");
    printf("   [2] Custom number of samples to scan (max: 100,000).\n");
    
    printf("   [0] Exit.\n");

    while (1) {
        int keyPress = _getch();
        if (keyPress == 0 || keyPress == 0xE0) {        //Extended key prefix
            keyPress = _getch();                          
        }
            if (keyPress == '0' || keyPress == KEY_INSTERT) {exit(EXIT_SUCCESS);}
            else if (keyPress == '1' || keyPress == KEY_END) {nSamples = 1000; break;}
            else if (keyPress == '2' || keyPress == KEY_DOWN) {printf("Enter the number of samples: ");
                int numInput = scanf("%d", &nSamples) ;
                
                if (numInput == 1) {  // (if the user input indeed is an integer)
                    if (nSamples>0 && nSamples<=100000){printf("\n"); break;
                    } else if (nSamples > 100000) {nSamples = 100000; printf("\n"); break;
                    } else if (nSamples <= 0) {nSamples = 1; printf("\n"); break;}  //CLAMP the nSamples
                } else {
                    nSamples = 1000; printf("\n"); break;
                }
            } 
            else {continue;}                           //Retry
    }

    //---------------------------------------------------------------
    //File name:
    printf("=========================================\n");
    printf("Type NEITHER spaces nor a file extension in the text..\n");
    if (defaultInputDir == 'T') {
        while (1) {
            printf("Enter the file name (max: 280 characters): "); //Leave space for file extension and extra characters

            char stringInput = scanf("%280s", fileDir);
            if (stringInput == 1) { //fileDir is a pointer to the array
                printf("\n");
                int error = checkDirectroy(fileDir, "r");

                if (error) {printf("File not found!\n"); continue;}
                else {break;}

            } else if (stringInput == EOF) {
                
                exit(EXIT_FAILURE);
            }
        }
    } else if (defaultInputDir == 'F') {
        while (1) {
            printf("Enter the directory path with the file name (max: 280 characters): ");

            char stringInput = scanf("%280s", fileDir);
            if (stringInput == 1) {
                printf("\n");
                int error = checkDirectroy(fileDir, "r");

                if (error) {printf("File not found!\n"); continue;}
                else {break;}
                
            } else if (stringInput == EOF) {
                
                exit(EXIT_FAILURE);
            }
        }
    }
    //---------------------------------------------------------------
    //Output:

    time_t timeNow = time(NULL);            //Get the seconds since 1970.
    char *dateAndTime = ctime(&timeNow);    //Convert it into english text.

    strtok(dateAndTime, " :\n");            //skip weekday.
    char *month = strtok(NULL, " :\n");
    char *day = strtok(NULL, " :\n");
    char *hour = strtok(NULL, " :\n");
    char *min = strtok(NULL, " :\n");
    char *sec = strtok(NULL, " :\n");
    char *year = strtok(NULL, " :\n");

    char finalDataAndTime[25];              //avoid overlapping.
    sprintf(finalDataAndTime, "_%s-%s-%s_%s-%s-%s", hour, min, sec, day, month, year); //Build the clean text for a file name.

    if (defaultOutputDir == 'T') {
        sprintf(outputDir, "power_quality_log_output%s", finalDataAndTime);
        
    } else if (defaultOutputDir == 'F') {
        printf("=========================================\n");
        printf("Do NOT use any spaces..\n");
        
        while (1) {
            printf("Enter the directory path for the output file without the final \\ (max: 280 characters): "); //Leave space for file extension and extra characters

            char stringInput = scanf("%280s", outputDir);
            if (stringInput == 1) {
                printf("\n");
                int error = checkDirectroy(outputDir, "w");

                if (error) {printf("Error finding path!\n"); continue;}
                else {
                    strcat(outputDir, "\\power_quality_log_output");
                    strcat(outputDir, dateAndTime);

                    break;
                }

            } else if (stringInput == EOF) {
                    
                exit(EXIT_FAILURE);
            }
        }
    }


    Inputs inputs;
    
    inputs.nSamples = nSamples;
    strcpy(inputs.fileDir, fileDir); //arrays are not modefiable lvalues
    strcpy(inputs.outputDir, outputDir);

    return inputs;
    
}