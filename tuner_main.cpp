#include "tuner_lib.h"

#define SAMPLE_RATE (44100)
#define FRAMES_PER_BUFFER (4096) /* must be a power of 2 for fftw */
#define FFT_SIZE FRAMES_PER_BUFFER

int main(int argc, char *argv[]) {
  paTestData data;

  /* initialize fft data */
  
  data.fft_in = fftw_alloc_real(FFT_SIZE);
  data.fft_out = fftw_alloc_complex(FFT_SIZE / 2 + 1);
  data.magnitude = new double[FFT_SIZE / 2 + 1];
  data.plan = fftw_plan_dft_r2c_1d(FFT_SIZE, data.fft_in, data.fft_out, FFTW_ESTIMATE);

  /* error variable */
  PaError err = paNoError;

  /* init PA */
  err = Pa_Initialize();
  if (err != paNoError) {
    printPaError(err);
  }
  
  /* number of devices and their info variables */
  int numDevices;
  int inDevNum; /*outDevNum; */
  int inChan; /* outChan; */ 
  double srate;
  const PaDeviceInfo *deviceInfo;

  /* determine device count and info */
  numDevices = Pa_GetDeviceCount();
  if ( numDevices < 0 ) {
    cout << "ERROR: Pa_CountDevices returned" << numDevices << endl;
    err = numDevices;
    printPaError(err);
  }

  /* TODO: */
  /* turn into a function */
  for (int i=0; i<numDevices ; i++) {
    deviceInfo = Pa_GetDeviceInfo( i );
    cout << "Device " << i << " Name: " << deviceInfo->name << endl;
    cout << "Max Inputs: " << deviceInfo->maxInputChannels << endl;
    cout << "Max Outputs: " << deviceInfo->maxOutputChannels << endl;
    cout << "Sample Rate: " << deviceInfo->defaultSampleRate << endl;
    cout << endl;
  }

  /* user select device parameters */
  cout << "Select the input device number: " << endl;
  cin >> inDevNum;

  /*
  cout << "Select the output device number: " << endl;
  cin >> outDevNum;
  */

  cout << "Select the amount of input channels: " << endl;
  cin >> inChan;

  /*
  cout << "Select the amount of output channels: " << endl;
  cin >> outChan;
  */

  deviceInfo = Pa_GetDeviceInfo( inDevNum );
  srate = deviceInfo->defaultSampleRate;

  /* stream parameters */
  PaStream* stream;
  PaStreamParameters inputParameters;
  /* PaStreamParameters outputParameters; */

  // bzero( &inputParameters, sizeof( inputParameters ) ); //not necessary if you are filling in all the fields
  inputParameters.channelCount = inChan;
  inputParameters.device = inDevNum;
  inputParameters.hostApiSpecificStreamInfo = nullptr;
  inputParameters.sampleFormat = paFloat32;
  inputParameters.suggestedLatency = Pa_GetDeviceInfo(inDevNum)->defaultLowInputLatency;
  inputParameters.hostApiSpecificStreamInfo = nullptr;

  /* bzero( &inputParameters, sizeof( outputParameters ) ); //not necessary if you are filling in all the fields
  outputParameters.channelCount = outChan;
  outputParameters.device = outDevNum;
  outputParameters.hostApiSpecificStreamInfo = nullptr;
  outputParameters.sampleFormat = paFloat32;
  outputParameters.suggestedLatency = Pa_GetDeviceInfo(outDevNum)->defaultLowOutputLatency;
  outputParameters.hostApiSpecificStreamInfo = nullptr;
  */

  /* open an audio i/o stream */
  err = Pa_OpenStream( &stream, 
                              &inputParameters, 
                              nullptr, 
                              srate,
                              FRAMES_PER_BUFFER, /* number of sample frames that PA
                                                    will request from callback */
                              paNoFlag,
                              pastreamCallback,
                              &data ); /* &data will be passed to Callback fn */

  if (err != paNoError) { printPaError(err); }

  /* start the stream */
  err = Pa_StartStream( stream );
  if (err != paNoError) { printPaError(err); }

  /* keep stream running until user presses Enter */
  cout << "Listening... press Enter to stop." << endl;
  cin.ignore();
  cin.get();

  /* stop the stream */
  err = Pa_StopStream( stream );
  if (err != paNoError) { printPaError(err); }

  /* closing stream */
  err = Pa_CloseStream( stream );
  if (err != paNoError) { printPaError(err); }

  /* terminate PA */
  err = Pa_Terminate();
  if (err != paNoError) { printPaError(err); }

  fftw_destroy_plan(data.plan);
  fftw_free(data.fft_in);
  fftw_free(data.fft_out);
  delete[] data.magnitude;
}
