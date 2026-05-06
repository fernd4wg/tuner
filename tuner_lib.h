#ifndef TUNER_LIB_H
#define TUNER_LIB_H

#include <iostream>
#include "portaudio.h"
#include <fftw3.h>

using namespace std;

struct paTestData
{
    double* fft_in; /* input buffer for fft */
    fftw_complex* fft_out; /* output buffer for fft */
    fftw_plan plan; /* prebuilt plan for fft execution */
    double* magnitude; /* array to hold magnitudes of fft output */
};

int pastreamCallback(const void *input, void *output,
                             unsigned long frameCount,
                             const PaStreamCallbackTimeInfo* timeInfo,
                             PaStreamCallbackFlags statusFlags,
                             void *userData);

void printPaError(PaError err);

#endif
