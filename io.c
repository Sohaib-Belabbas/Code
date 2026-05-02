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

            while ((fgets(line, sizeof(line), file) != NULL) && i < *nSamples) {   //Iterate through the file's lines or the desired number of samples.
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

            fclose(file);                                       //Save and close the file..
            return samplePtr;

        } else {
            printf("Error opening the file with the name \"%s\".\n", fileName);

            free(samplePtr);
            fclose(file);                                          
            return NULL;
        }

    } else {
        printf("Error allocating memory for %d lines.\n", *nSamples);
        return NULL;
    }
}

void writeOutput(char outputFileName[], 
                    Phases RMS, Phases DC_offset,
                    Phases amplitude, Phases peakToPeak,
                    int clipCount, double *clipTimestamp,
                    Tolerance compliance) {

    //Creating a new text file:
    FILE *output = fopen(outputFileName, "w");
    
    //Writing the output:
    //------------------------------------------------------------
    fprintf(output, "The RMS voltage of phase A is ");
    if (compliance.phaseA == 'N') {fprintf(output, "NOT ");}
    fprintf(output, "within the (EN 50160) compliant range!\n");

    fprintf(output, "The RMS voltage of phase B is ");
    if (compliance.phaseB == 'N') {fprintf(output, "NOT ");}
    fprintf(output, "within the (EN 50160) compliant range!\n");

    fprintf(output, "The RMS voltage of phase C is ");
    if (compliance.phaseC == 'N') {fprintf(output, "NOT ");}
    fprintf(output, "within the (EN 50160) compliant range!\n");
    //------------------------------------------------------------
    fprintf(output, "Results:\n");
    fprintf(output, "The RMS voltages for phases A, B, and C are %.3lf, %.3lf, and %.3lf respectively.\n",(RMS.phaseA), (RMS.phaseB), (RMS.phaseC));
    fprintf(output, "The DC offsets for phases A, B, and C are %.3lf, %.3lf, and %.3lf respectively.\n",(DC_offset.phaseA), (DC_offset.phaseB), (DC_offset.phaseC));
    fprintf(output, "The amplitude for phases A, B, and C are %.3lf, %.3lf, and %.3lf respectively.\n",(amplitude.phaseA), (amplitude.phaseB), (amplitude.phaseC));
    fprintf(output, "The peak-to-peak voltages for phases A, B, and C are %.3lf, %.3lf, and %.3lf respectively.\n",(peakToPeak.phaseA), (peakToPeak.phaseB), (peakToPeak.phaseC));
    fprintf(output, "There was %d clipped samples.\n", clipCount+1);
    
    //Flagging clipped samples:
    if (clipCount >= 0) {
        fprintf(output, "The timestamps of clipped samples are ");

        for (int j = 0; j < clipCount; j++) {
            if (j > 0 && j < clipCount - 1) {fprintf(output, ", ");
            } else if (j == clipCount - 1) {fprintf(output, ", and ");}

            fprintf(output, "%.1lfms", 1e+3 * clipTimestamp[j]);

        }
        fprintf(output, ".\n");
    }

    fclose(output);

}