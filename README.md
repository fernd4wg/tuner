# *Main Goals*
- *Make a Tuner.*
  - Perform FFT on incoming audio from PortAudio (PA) streams.
  - Determine the most prevalent frequenc(y/ies) and give note.

# *Inner Goals*
- Make a success program where user types in note of choice.
- User plays note on instrument near their microphone until they reach their desired note.
  - Update the note every time they play their instrument again.

# *Current Program Use*
- Gets a list of available devices through PA.

# *Things I have learned*
## Nyquist symmetry (or Hermitian symmetry) ##

- Because the audio we are getting is **real-valued** (no imaginary) the FFT has a guarantee. 
  - Bins *i* and bins *N - i* are always complex conjugates, where N is the FFT_SIZE.
    - bin[i] =  a + bi
    - bin[N - i] = a - bi
  - Both of these bins carry the exact same magnitude information.
  - FFT output if N was 8:
      `
      Bin 0  ←  unique (DC, 0 Hz)
      Bin 1  ←  unique
      Bin 2  ←  unique
      Bin 3  ←  unique
      Bin 4  ←  unique (Nyquist, highest frequency)
      Bin 5  ←  mirror of Bin 3
      Bin 6  ←  mirror of Bin 2
      Bin 7  ←  mirror of Bin 1
      `
    - So here we can see that the amount of bins that matter are N - 1
    - The Nyquist frequency is `sample rate / 2` in our case our sample rate is 44100 Hz therefore, our Nyquist frequency is 22050 Hz.
    -   Frequencies above the Nyquist would require more samples per cycle than we have so they are physically impossible to distinguish from lower frequencies. The FFT output above the Nyquist is therefore just a mathematical echo of what is already below it - no new info. 
