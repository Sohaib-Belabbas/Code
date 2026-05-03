Welcome to the Power Waveform Quality Analyzer program.
Author: Sohaib Belabbas.
Date: 03 May 2026.
Github repository: https://github.com/Sohaib-Belabbas/PowerQualityWaveformAnalyser
    Latest commits: https://github.com/Sohaib-Belabbas/PowerQualityWaveformAnalyser/tree/Finalisation

What it does:
    1. Accepts several inputs to give a result based on what the user wants
    2. Takes in a file name or directory paths for a three-phase power waveform (.csv) file.
    3. The file must contain the important measurements and timestams to allow for the next step.
    4. Calculates power metrics and does a few checks to then write them as an output (.txt) file in the chosen directory.
    5. Exits out automatically after finishing and provides the (..._output_time_date.txt) file.

Compile the code:
    1. IMPORTANT: Install GCC on windows (extract the content of the zip folder from https://winlibs.com/ into C:\MinGW)
    2. In a .bat file located in the same folder as the source code (for ease of use), add in the following lines:
        set GCC=C:\MinGW\bin\gcc.exe
        %GCC% -std=c99 -I. main.c input.c waveform.c io.c -o run

    4. Explanation: Locate gcc.exe in MinGW folder and put its path into the first line. 
                    Then, use the variable %GCC% to compile in the second line
    5. You will get run.exe to then simply run the program.
    6. NOTE: compile.bat is already provided for direct use.
    7: Launch Flags:
        -std=c99 : target c99 and reject any newer features
       -I. : include the following files (. is for the source folder, and for accessing a different folder, do -I"full path" .c files)
       -o name : returns the compilation output as name.exe 
     
Run the code (after opening run.exe):
    1. Press 1, 2 or 0 (both regular and numpad keys) at the prompts.
    2. Enter any number or text required correctly and press Enter.
    3. Avoid writing spaces all-together (Ensure the directory and the file name contain no spaces.)
    4. Examples: if the power_quality_log.csv file is in desktop, input the following: c:\users\(your_username)\Desktop\power_quality_log
    5. The program will create a new output file without deleting the old ones.

The accepted format for the (.csv) file is:
    Timestamp, phaseA voltage, phaseB voltage, phaseC voltage, line current, frequency, power factor, and total harmonic disorder.

The calculated metrics for each phase are:
    RMS voltage, amplitude voltage, peak-to-peak voltage.

The checks also cover:
    1. Samples that went over the sensor's hard limit of 325 V and then got clipped at that limit.
    2. Tolerance compiliance of the RMS voltages to ensure they are within 207.0 and 253.0 V.
