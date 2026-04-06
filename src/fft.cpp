#include "fft.h"
#include <cmath>

FFTProcessor::FFTProcessor(int size, float threshold)
    : size(size)
    , threshold(threshold)
    , toneDetected(false)
{
    input  = (double*) fftw_malloc(sizeof(double) * size);
    output = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * (size / 2 + 1));    //because of FFT symmetry
    plan   = fftw_plan_dft_r2c_1d(size, input, output, FFTW_ESTIMATE);
}

FFTProcessor::~FFTProcessor() {
    fftw_destroy_plan(plan);
    fftw_free(input);
    fftw_free(output);
}

void FFTProcessor::process(std::vector<float> samples) {
    
    if((int)samples.size() < size ) return; //guard for safety

    for (int i = 0; i < size; i++)
        input[i] = samples[i];

    fftw_execute(plan);

    // bin 8 corresponds to ~700Hz at 44100Hz/512
    int targetBin = 8;
    double real = output[targetBin][0];
    double imag = output[targetBin][1];
    double magnitude = std::sqrt(real * real + imag * imag) / size;

    toneDetected = magnitude > threshold;
}

bool FFTProcessor::isTonePresent() {
    return toneDetected;
}