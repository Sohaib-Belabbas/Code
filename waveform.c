#include "io.h"
#include "waveform.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h> 

void calculateMetrics(WaveformSample *samplePtr, int nSamples,
                        Phases *sum, Phases *sumSquare,
                        Phases *max, Phases *min,
                        Phases *RMS, Phases *DC_offset,
                        Phases *amplitude, Phases *peakToPeak,
                        int *clipCount, double *clipTimestamp,
                        Tolerance *compliance) {

                            
double maxVoltage = 324.999;

//-------------------------------------------------------------------------------------------------
//Looping through the samples:
    for (int i = 0; i < nSamples; i++) {
        WaveformSample *currentSample = (samplePtr + i);
        
        (sum -> phaseA) += (currentSample -> voltagePhaseA);
        (sumSquare -> phaseA) += (currentSample -> voltagePhaseA)*(currentSample -> voltagePhaseA);

        (sum -> phaseB) += (currentSample -> voltagePhaseB);
        (sumSquare -> phaseB) += (currentSample -> voltagePhaseB)*(currentSample -> voltagePhaseB);

        (sum -> phaseC) += (currentSample -> voltagePhaseC);
        (sumSquare -> phaseC) += (currentSample -> voltagePhaseC)*(currentSample -> voltagePhaseC);

        //Finding the maximum and minimum values of each phase:
        if (i==0) {
            (max -> phaseA) = (currentSample -> voltagePhaseA);
            (max -> phaseB) = (currentSample -> voltagePhaseB);
            (max -> phaseC) = (currentSample -> voltagePhaseC);

            (min -> phaseA) = (currentSample -> voltagePhaseA);
            (min -> phaseB) = (currentSample -> voltagePhaseB);
            (min -> phaseC) = (currentSample -> voltagePhaseC);

        } else{
            if ((currentSample -> voltagePhaseA) >= max -> phaseA) {
                (max -> phaseA) = (currentSample -> voltagePhaseA);

            } else if ((currentSample -> voltagePhaseA) <= min -> phaseA) {
                (min -> phaseA) = (currentSample -> voltagePhaseA);

            }

            if ((currentSample -> voltagePhaseB) >= max -> phaseB) {
                (max -> phaseB) = (currentSample -> voltagePhaseB);

            } else if ((currentSample -> voltagePhaseB) <= min -> phaseB) {
                (min -> phaseB) = (currentSample -> voltagePhaseB);
            }

            if ((currentSample -> voltagePhaseC) >= max -> phaseC) {
                (max -> phaseC) = (currentSample -> voltagePhaseC);

            } else if ((currentSample -> voltagePhaseC) <= min -> phaseC) {
                (min -> phaseC) = (currentSample -> voltagePhaseC);

            }
        }

        //Counting voltages over the limit 324.9V:

        
        if (fabs(currentSample -> voltagePhaseA) >= maxVoltage ||
            fabs(currentSample -> voltagePhaseB) >= maxVoltage ||
            fabs(currentSample -> voltagePhaseC) >= maxVoltage){

            (*clipCount)++;

            clipTimestamp[(*clipCount)] = (currentSample -> timestamp);
            
        }

    }

//-------------------------------------------------------------------------------------------------
    //Calculating the metrics:
    
    (RMS -> phaseA) = sqrt((sumSquare -> phaseA) / nSamples); //Square root of the mean of the square of v(t)
    (RMS -> phaseB) = sqrt((sumSquare -> phaseB) / nSamples);
    (RMS -> phaseC) = sqrt((sumSquare -> phaseC) / nSamples);

    (DC_offset -> phaseA) = (sum -> phaseA) / nSamples;
    (DC_offset -> phaseB) = (sum -> phaseB) / nSamples;
    (DC_offset -> phaseC) = (sum -> phaseC) / nSamples;

    (amplitude -> phaseA) = (RMS -> phaseA) * sqrt(2);
    (amplitude -> phaseB) = (RMS -> phaseB) * sqrt(2);
    (amplitude -> phaseC) = (RMS -> phaseC) * sqrt(2);

    (peakToPeak -> phaseA) = (max -> phaseA) - (min -> phaseA);
    (peakToPeak -> phaseB) = (max -> phaseB) - (min -> phaseB);
    (peakToPeak -> phaseC) = (max -> phaseC) - (min -> phaseC);

    //Tolerance compliance check: ('Y': RMS within +-10% tolerance.. 'N' : not)
    double minRMS = 207.0;
    double maxRMS = 253.0;

    if ((RMS -> phaseA) <= maxRMS && (RMS -> phaseA) >= minRMS) {compliance -> phaseA = 'Y';} //Default value of compliance is 'N'

    if ((RMS -> phaseB) <= maxRMS && (RMS -> phaseB) >= minRMS) {compliance -> phaseB = 'Y';}

    if ((RMS -> phaseC) <= maxRMS && (RMS -> phaseC) >= minRMS) {compliance -> phaseC = 'Y';}
    
    return;
}