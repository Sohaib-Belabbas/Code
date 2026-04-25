#ifndef waveform
#define waveform

#define nPhases 3       //Compile time constant
#define peakPerPhase 20 //Within the 10 cycle window.


typedef struct Phases{ //For forward declaration
    double phaseA;
    double phaseB;
    double phaseC;
} Phases;

typedef struct Tolerance{ //'Y': RMS within tolerance.. 'N' : not.
    char phaseA;
    char phaseB;
    char phaseC;
} Tolerance;

typedef struct WaveformSample WaveformSample; //Forward declaration

void calculateMetrics(WaveformSample *samplePtr, int nSamples,
                    Phases *sum, Phases *sumSquare,
                    Phases *max, Phases *min,
                    Phases *RMS, Phases *DC_offset,
                    Phases *amplitude, Phases *peakToPeak,
                    int *clipCount, double *clipTimestamp,
                    Tolerance *compliance);



#endif