#include "timing.h"

TimingClassifier::TimingClassifier(int dotThreshold, int dashThreshold)
    : dotThreshold(dotThreshold)
    , dashThreshold(dashThreshold)
    , onCount(0)
    , offCount(0)
    , previous(false)
    , lastEvent(Event::NONE)
{}

void TimingClassifier::update(bool toneOn) {
    lastEvent = Event::NONE;

    if (toneOn) {
        onCount++;
        if (!previous) {
            // rising edge — classify the silence that just ended
            if (offCount >= dashThreshold * 2)
                lastEvent = Event::WORD_GAP;
            else if (offCount >= dashThreshold)
                lastEvent = Event::LETTER_GAP;
            offCount = 0;
        }
    } else {
        offCount++;
        if (previous) {
            // falling edge — classify the tone that just ended
            if (onCount >= dashThreshold)
                lastEvent = Event::DASH;
            else if(onCount >= 1) //to not be as sensitive as 1 frame dots aka phantom dots
                lastEvent = Event::DOT;
            onCount = 0;
        }

        if (offCount == dashThreshold * 2) {    //check word gap during silence
            lastEvent = Event::WORD_GAP;
        }
    }

    previous = toneOn;
}

Event TimingClassifier::getEvent() {
    return lastEvent;
}