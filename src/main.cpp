#include <iostream>
#include <thread>
#include <chrono>
#include "audio.h"
#include "signal.h"
#include "timing.h"
#include "decoder.h"

int main() {
    AudioCapture audio;
    SignalProcessor signalP;
    TimingClassifier tC;
    Decoder decoder;

    if (!audio.start()) {
        std::cerr << "Failed to start audio capture\n";
        return 1;
    }
    
 
while (true) {
    float rms = audio.getRMS();
    signalP.receive(rms);
    bool toneOn = signalP.isToneOn();
    //std::cout << "RMS: " << rms << " toneOn: " << toneOn << "\n";
    tC.update(toneOn);
    Event event = tC.getEvent();
    decoder.receive(event);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}


    audio.stop();
    return 0;
}