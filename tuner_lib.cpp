#include "tuner_lib.h"
#include "portaudio.h"
#include <iostream>
#include <math.h>
#include <fftw3.h> /* not sure if i will use this yet (or how) */
#define SAMPLE_RATE (44100)


/* 
 * This routine will be called by the PortAudio engine when audio is needed.
 * It may be called at interrupt level on some machines so don't do anything
 * that could mess up the system like calling malloc() or free().
*/ 

int pastreamCallback(const void *input, void *output,
                             unsigned long frameCount,
                             const PaStreamCallbackTimeInfo* timeInfo,
                             PaStreamCallbackFlags statusFlags,
                             void *userData) {
  /* cast data through stream to our structure */
  paTestData* data = (paTestData*)userData;
  float* out = (float*)output;
  const float* in = (const float*)input;

  if (in == nullptr) {return paContinue;}

  /* define behavior for output */

  /* copy incoming audio frames to fft input buffer for processing */
  for (unsigned long i=0; i<frameCount; i++) {
	double window = 0.5 * (1.0 - cos(2.0 * M_PI * i / (frameCount - 1)));
	data->fft_in[i] = (double)in[i] * window;
  }

  /* execute the fft using prebuilt plan in userData */
  fftw_execute(data->plan);

  /* calculate magnitudes */
  for (unsigned long i = 0; i < frameCount / 2 + 1; i++) {
    double real = data->fft_out[i][0];
    double imag = data->fft_out[i][1];
    data->magnitude[i] = sqrt(real * real + imag * imag);
  }

  /* find dominant frequency */
  int peak_bin = 0;
  for (unsigned long i = 1; i < frameCount / 2 + 1; i++) {
      /* if the current bin has a higher magnitude than the previous peak */
      if (data->magnitude[i] > data->magnitude[peak_bin]) {
          /* update the peak bin */
          peak_bin = i;
      }
  }

  double peak_freq = (double)peak_bin * SAMPLE_RATE / frameCount;
  cout << "Dominant frequency: " << peak_freq << " Hz" << endl;

  return paContinue;
}

void printPaError(PaError err) {
  cout << "PortAudio Error: " << Pa_GetErrorText( err ) << endl;
}


