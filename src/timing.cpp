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
            else if (offCount >= dotThreshold)
                lastEvent = Event::LETTER_GAP;
            offCount = 0;
        }
    } else {
        offCount++;
        if (previous) {
            // falling edge — classify the tone that just ended
            if (onCount >= dashThreshold)
                lastEvent = Event::DASH;
            else
                lastEvent = Event::DOT;
            onCount = 0;
        }
    }

    previous = toneOn;
}

Event TimingClassifier::getEvent() {
    return lastEvent;
}