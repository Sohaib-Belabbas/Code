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
#include <conio.h> //Character reading library for windows.                        

//Headers:
#include "io.h"
#include "waveform.h"
#include "input.h"
#include "input.h"

//Definitions:


//------------------------------Main function:---------------------------------------------------------------------------------------------------
int main() {
    //Local variables:
    
    Inputs inputs = getInput();

    strcat(inputs.fileDir, ".csv"); //Add the file extension
    strcat(inputs.outputDir, ".txt");

    WaveformSample *samples = readFile(inputs.fileDir, &inputs.nSamples);
    //-------------------------------------------------------------------------------------------------------------------------------------
    if ((samples != NULL) && (inputs.nSamples > 0)) {
    
    Phases sum = {0}, sumSquare = {0}, max = {0}, min = {0};
    Phases RMS = {0}, DC_offset = {0}, amplitude = {0}, peakToPeak = {0};
    Tolerance compliance = {'N', 'N', 'N'};

    int clipCount = -1;
    double clipTimestamp[nPhases * peakPerPhase] = {0};
    
    calculateMetrics(samples, inputs.nSamples, &sum, &sumSquare, &max, &min, &RMS, &DC_offset, &amplitude, &peakToPeak, &clipCount, clipTimestamp, &compliance);

    writeOutput(inputs.outputDir, RMS, DC_offset, amplitude, peakToPeak, clipCount, clipTimestamp, compliance);
    
    free(samples);

    }else {return 1;}
    //-------------------------------------------------------------------------------------------------------------------------------------

    return 0;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------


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