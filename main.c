//Coursework: Power Quality Waveform Analyser
//Electrical and Electronic Engineering | Academic Year 2025–26
//Author: Sohaib Belabbas
//Student ID: 25058208
//Date: 2024-06-01

//Description: 
    //This is the main file for the coursework.
    //Its purpose is to analyse AC-Power data,
    //compute key power quality metrics,
    //and report any anomalies.

//Standard libraries:
#include <stdio.h> //Standard input/output library.
#include <stdlib.h> //Standard memory and conversion library.
#include <string.h> //Library for handling arrays of characters (strings).
#include <time.h> //Library for handling date and time.
#include <ctype.h> //Library for character handling.
#include <math.h> //Library for mathematical functions.


//Definitions:
#define nPhases 3 //Compile time constant
#define peakPerPhase 20 //Within the 10 cycle window.


typedef struct {
    double timestamp; //Time of the measurement up to 0.2 seconds.
    double voltagePhaseA; //First phase voltage (Volts).
    double voltagePhaseB; //Second phase voltage shifted 120 degrees after phase A (Volts).
    double voltagePhaseC; //Third phase voltage shifted 120 degrees before phase A (Volts).
    double lineCurrent; //line current magnitude (Ampers).
    double frequency; //Frequency of the AC power supply (Hertz).
    double powerFactor; //Ratio of real power to apparent power.
    double thd; //Total Harmonic Distortion percentage (%).

} WaveformSample;

typedef struct {
    double phaseA;
    double phaseB;
    double phaseC;
} Phases;


//Function prototypes:
WaveformSample *allocateMemory (int nSamples);              //nSamples: The number of samples in the data.
void freeMemory (void *ptr);                                //ptr: A pointer to allocated memory to free.

//------------------------------Main function:---------------------------------------------
int main() {
    //Local variables:
    int nSamples = 1000;      
    int clipCount = -1;                              
    int coloumns = 8;

    double interval = 0.2e-3;                               //0.2 ms interval = 5000 samples per second.
    double peakVoltage = 324.90;
    double voltageLimit = 325.0;
    double sumPhaseA= 0.0, sumSquarePhaseA = 0.0, sumPhaseB= 0.0, sumSquarePhaseB = 0.0, sumPhaseC= 0.0, sumSquarePhaseC = 0.0;
    
    double *toClip[nPhases * peakPerPhase] = {0}; //size needs to be compile time constant for a variable length array (VLA).
    double toClipTimestamp[nPhases * peakPerPhase] = {-1};

    char fileName[] = "power_quality_log.csv";
    
    //---------------------------------------------------------
    //Data memory allocation:
    FILE* file = fopen(fileName, "r");                      //Read the CSV file to extract data.

    if (file != NULL) {
        char line[256];                                     //Maximum of 256 character per line
        fgets(line, sizeof(line), file);                    //Go through the header.

        WaveformSample *samplePtr = allocateMemory(nSamples);

        if (samplePtr != NULL) {
            //Populating the allocated memory:
            int i = 0;

            Phases max, min;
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


                //Calculating the sums across 3 phases:
                sumPhaseA += (currentSample -> voltagePhaseA);
                sumSquarePhaseA += (currentSample -> voltagePhaseA)*(currentSample -> voltagePhaseA);

                sumPhaseB += (currentSample -> voltagePhaseB);
                sumSquarePhaseB += (currentSample -> voltagePhaseB)*(currentSample -> voltagePhaseB);

                sumPhaseC += (currentSample -> voltagePhaseC);
                sumSquarePhaseC += (currentSample -> voltagePhaseC)*(currentSample -> voltagePhaseC);


                //Finding the maximum and minimum values of each phase:
                if (i==0) {
                    max.phaseA = (currentSample -> voltagePhaseA);
                    max.phaseB = (currentSample -> voltagePhaseB);
                    max.phaseC = (currentSample -> voltagePhaseC);

                    min.phaseA = (currentSample -> voltagePhaseA);
                    min.phaseB = (currentSample -> voltagePhaseB);
                    min.phaseC = (currentSample -> voltagePhaseC);
                } else{
                    if ((currentSample -> voltagePhaseA) >= max.phaseA) {
                        max.phaseA = (currentSample -> voltagePhaseA);

                    } else if ((currentSample -> voltagePhaseA) <= min.phaseA) {
                        min.phaseA = (currentSample -> voltagePhaseA);

                    }

                    if ((currentSample -> voltagePhaseB) >= max.phaseB) {
                        max.phaseB = (currentSample -> voltagePhaseB);

                    } else if ((currentSample -> voltagePhaseB) <= min.phaseB) {
                        min.phaseB = (currentSample -> voltagePhaseB);
                    }

                    if ((currentSample -> voltagePhaseC) >= max.phaseC) {
                        max.phaseC = (currentSample -> voltagePhaseC);

                    } else if ((currentSample -> voltagePhaseC) <= min.phaseC) {
                        min.phaseC = (currentSample -> voltagePhaseC);

                    }
                }

                //Counting voltages over the limit 324.9V:

                if (abs(currentSample -> voltagePhaseA) >= peakVoltage){
                    clipCount++;

                    toClip[clipCount] = &(currentSample -> voltagePhaseA);
                    toClipTimestamp[clipCount] = (currentSample -> timestamp);
                    
                }

                 if (abs(currentSample -> voltagePhaseB) >= peakVoltage){
                    clipCount++;

                    toClip[clipCount] = &(currentSample -> voltagePhaseB);
                    toClipTimestamp[clipCount] = (currentSample -> timestamp);
                    
                }

                 if (abs(currentSample -> voltagePhaseC) >= peakVoltage){
                    clipCount++;

                    toClip[clipCount] = &(currentSample -> voltagePhaseC);
                    toClipTimestamp[clipCount] = (currentSample -> timestamp);
                    
                }

                i++;
            }//END OF LOOP
            //---------------------------------------------------------
            //Calculating the metrics:
            Phases RMS = {0};
            Phases DC_offset = {0};
            Phases amplitude = {0};
            Phases peakToPeak = {0};


            RMS.phaseA = sqrt(sumSquarePhaseA / nSamples); //Square root of the mean of the square of v(t)
            RMS.phaseB = sqrt(sumSquarePhaseB / nSamples);
            RMS.phaseC = sqrt(sumSquarePhaseC / nSamples);

            DC_offset.phaseA = sumPhaseA / nSamples;
            DC_offset.phaseB = sumPhaseB / nSamples;
            DC_offset.phaseC = sumPhaseC / nSamples;

            amplitude.phaseA = RMS.phaseA * sqrt(2);
            amplitude.phaseB = RMS.phaseB * sqrt(2);
            amplitude.phaseC = RMS.phaseC * sqrt(2);

            peakToPeak.phaseA = max.phaseA - min.phaseA;                                                                       // PROBLEM !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
            peakToPeak.phaseB = max.phaseB - min.phaseB;                                                                // PROBLEM !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
            peakToPeak.phaseC = max.phaseC - min.phaseC;                                                        // PROBLEM !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

            //---------------------------------------------------------
            //Console messages:
            printf("The RMS voltages for phases A, B, and C are %.3lf, %.3lf, and %.3lf respectively.\n",RMS.phaseA, RMS.phaseB, RMS.phaseC);
            printf("The DC offsets for phases A, B, and C are %.3lf, %.3lf, and %.3lf respectively.\n",DC_offset.phaseA, DC_offset.phaseB, DC_offset.phaseC);
            printf("The amplitude for phases A, B, and C are %.3lf, %.3lf, and %.3lf respectively.\n",amplitude.phaseA, amplitude.phaseB, amplitude.phaseC);
            printf("The max and min are: %.3lf %.3lf\n", max.phaseA, min.phaseA);
            printf("The peak-to-peak voltages for phases A, B, and C are %.3lf, %.3lf, and %.3lf respectively.\n",peakToPeak.phaseA, peakToPeak.phaseB, peakToPeak.phaseC);
            printf("There was %d samples over the peak limit.\n", clipCount);
            
            //---------------------------------------------------------
            //Clipping the samples:
            if (clipCount >= 0) {
                printf("Clipping samples at the timestamps: ");

                for (int j = 0; j < clipCount; j++) {
                    double toClipValue = *(toClip[j]);

                    if (toClipValue > 0) {
                        *(toClip[j]) = voltageLimit; //Cannot use toClipValue,
                                                                        //as it only holds the value 
                    } else if (toClipValue < 0) {                           //but not the address to make changes.
                        *(toClip[j]) = -voltageLimit;     

                    }
                    
                    if (j > 0 && j < clipCount - 1) {printf(", ");
                    } else if (j == clipCount - 1) {printf(", and ");}

                    printf("%.3lf", toClipTimestamp[j]);

                }
                printf(".\n");
            }
            //---------------------------------------------------------
            //Checking the values for the compliant range (207<RMS<253):
            freeMemory(samplePtr);
        }else{
            printf("Error allocating memory with %d Samples.\n", nSamples);
        }
    } else {
        printf("Error opening the file with the name \"%s\".\n", fileName);

    }

    fclose (file);                                          //Save and close the file.
    return 0;
}
//----------------------------------------------------------------------------------------


//Function definitions:

//Allocate memory for an array of samples:
WaveformSample *allocateMemory (int nSamples){ 
    
    if ((nSamples > 0) && (nSamples <= 100000)) {           //Check for valid number.
         WaveformSample *samples = malloc(nSamples * sizeof(WaveformSample));
        
        return samples; //Return pointer to allocated memory.
    } else {return NULL;} //ERROR
}

//Free the memory allocated with an address:
void freeMemory (void *ptr) {
    free(ptr);
    
}

//The following commits are prior to the earliest real git commit

//git commit -m "Set up main structure and function prototypes. (05/04/2026, 11:00)" 
//git commit -m "Implement memory allocation and deallocation functions. (05/04/2026, 12:00)"
//git commit -m "Implement basic safety features. (05/04/2026, 15:00)"
//git commit -m "Create the main function with its local variables (limits, number of lines...).(07/04/2026 12:00)"
//git commit -m "Prepare the while and for loops with the index and pointer. (07/04/2026 12:30)"
//git commit -m "Finish the reading of data and organise them for maths. (07/04/2026 13:00)"
//git commit -m "Start with calculating the RMS (08/04/2026 19:00)"
//git commit -m "Check and fix issues with the loop and calculations. (09/04/2026 13:00)"
//git commit -m "Add meaningful prints for console. (09/04/2026 13:30)"
//git commit -m "Add additional helpful structures and variables for metrics. (10/04/2026 14:00)"
//git commit -m "Fix the syntax and variable typos in calculations. (11/04/2026 10:00)"
//git commit -m "Clipping. (11/04/2026 10:00)"