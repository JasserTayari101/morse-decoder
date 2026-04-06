#include <iostream>
#include <thread>
#include <chrono>
#include "audio.h"
#include "signal.h"
#include "edge.h"
#include "timing.h"
#include "decoder.h"
#include <string>


std::string eventToString(Event e) {
    switch(e) {
        case Event::DOT:        return "DOT";
        case Event::DASH:       return "DASH";
        case Event::LETTER_GAP: return "LETTER_GAP";
        case Event::WORD_GAP:   return "WORD_GAP";
        default:                return "NONE";
    }
}

int main() {
    AudioCapture audio;
    SignalProcessor signalP;
    EdgeDetector ed;
    TimingClassifier tC;
    Decoder decoder;
    

    if (!audio.start()) {
        std::cerr << "Failed to start audio capture\n";
        return 1;
    }

    std::cout << "Listening... speak into your mic\n";

    for (int i = 0; i < 50; i++) {
        float rms = audio.getRMS();
        std::cout << "RMS: " << rms << "\n";

        signalP.receive(rms);
        bool toneOn = signalP.isToneOn();
        std::cout <<"Tone on: "<< toneOn << "\n";

        ed.receive(toneOn);
        if(ed.risingEdge())
            std::cout<<"Rising!\n";
        if(ed.fallingEdge())
            std::cout<<"Falling!\n";
        
            
        tC.update(toneOn);
        Event event = tC.getEvent();
        
        if(event != Event::NONE)
            std::cout << "Event= " << eventToString(event) << "\n";
        decoder.receive(event);
        
        std::cout<<"\n\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    audio.stop();
    return 0;
}