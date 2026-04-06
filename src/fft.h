#pragma once
#include <fftw3.h>
#include <vector>

class FFTProcessor {
public:
    FFTProcessor(int size = 512, float threshold = 0.1f);
    ~FFTProcessor();

    void process(std::vector<float> samples);
    bool isTonePresent();

private:
    int size;
    float threshold;
    double* input;
    fftw_complex* output;
    fftw_plan plan;
    bool toneDetected;
};