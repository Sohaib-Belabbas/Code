#ifndef io
#define io


typedef struct WaveformSample{//For forward declaration
double timestamp; //Time of the measurement up to 0.2 seconds.
double voltagePhaseA; //First phase voltage (Volts).
double voltagePhaseB; //Second phase voltage shifted 120 degrees after phase A (Volts).
double voltagePhaseC; //Third phase voltage shifted 120 degrees before phase A (Volts).
double lineCurrent; //line current magnitude (Ampers).
double frequency; //Frequency of the AC power supply (Hertz).
double powerFactor; //Ratio of real power to apparent power.
double thd; //Total Harmonic Distortion percentage (%).

} WaveformSample;

WaveformSample *readFile(char fileName[], int *nSamples);

typedef struct Phases Phases;//Forward declaration
typedef struct Tolerance Tolerance;

void writeOutput(char fileName[], 
                    Phases RMS, Phases DC_offset,
                    Phases amplitude, Phases peakToPeak,
                    int clipCount, double *clipTimestamp,
                    Tolerance compliance);




#endif 