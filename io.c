#include "io.h"
#include "waveform.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <math.h>


//Allocate memory for an array of samples:
WaveformSample *allocateMemory (int nSamples){ 
    
    if ((nSamples > 0) && (nSamples <= 100000)) {               //Check for valid number.
         WaveformSample *samples = malloc(nSamples * sizeof(WaveformSample));
        
        return samples; //Return pointer to allocated memory.
    } else {return NULL;} //ERROR
}

WaveformSample *readFile(char fileName[], int *nSamples) {
    WaveformSample *samplePtr = allocateMemory(*nSamples);

    if (samplePtr != NULL) {
        FILE *file = fopen(fileName, "r");                      //Read the CSV file to extract data.

        if (file != NULL) {
            char line[256];                                     //Maximum of 256 character per line
            fgets(line, sizeof(line), file);                    //Go through the header.

            //Populating the allocated memory:
            int i = 0;

            while (fgets(line, sizeof(line), file) != NULL) {   //Iterate through the file's lines.
                WaveformSample *currentSample = (samplePtr + i);

                //Setting the coloumns to their correct values:
                char *token = strtok(line,",\n");               //Read from the start and stop before reaching a comma or a new line.
                currentSample -> timestamp = atof(token);       //Convert from string to double.


                token = strtok(NULL,",\n");                     //Continue from after the comma and repeat.
                currentSample -> voltagePhaseA = atof(token);

                token = strtok(NULL,",\n");
                currentSample -> voltagePhaseB = atof(token);

                token = strtok(NULL,",\n");
                currentSample -> voltagePhaseC = atof(token);

                token = strtok(NULL,",\n");
                currentSample -> lineCurrent = atof(token);

                token = strtok(NULL,",\n");
                currentSample -> frequency = atof(token);

                token = strtok(NULL,",\n");
                currentSample -> powerFactor = atof(token);

                token = strtok(NULL,",\n");
                currentSample -> thd = atof(token);
                
                i++;
            }
            printf("%d lines have been successfully read\n", i);

            *nSamples = i;

            fclose(file);                                          //Save and close the file..
            return samplePtr;

        } else {
            printf("Error opening the file with the name \"%s\".\n", fileName);

            free(samplePtr);
            fclose(file);                                          
            return NULL;
        }

    } else {
        printf("Error allocating memory for %d lines.\n", nSamples);
        return NULL;
    }
}

int writeOutput(char fileName[], ) {


}