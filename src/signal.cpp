#include "signal.h"

SignalProcessor::SignalProcessor(float alpha, float sensitivity)
    :   alpha(alpha),
        sensitivity(sensitivity),
        current_rms(0.0f),
        ema(0.05f)
    {}


SignalProcessor::~SignalProcessor() {}

void SignalProcessor::receive(float rms) {
    current_rms = rms;
    if (!isToneOn()) {
        ema = alpha * rms + (1 - alpha) * ema;
    }
}

bool SignalProcessor::isToneOn(){
    return (current_rms > sensitivity*ema);
}
    