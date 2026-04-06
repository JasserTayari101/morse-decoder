#include <iostream>
#include <thread>
#include <chrono>
#include "audio.h"
#include "signal.h"
#include "timing.h"
#include "decoder.h"
#include "fft.h"

int main() {
    AudioCapture audio;
    TimingClassifier tC;
    Decoder decoder;
    FFTProcessor fft;

    if (!audio.start()) {
        std::cerr << "Failed to start audio capture\n";
        return 1;
    }
    
 
while (true) {
    auto samples = audio.getSamples();
    fft.process(samples);
    bool toneOn = fft.isTonePresent();
    
    tC.update(toneOn);
    Event event = tC.getEvent();
    decoder.receive(event);
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
}


    audio.stop();
    return 0;
}