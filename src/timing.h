#pragma once

enum class Event {
    NONE,
    DOT,
    DASH,
    LETTER_GAP,
    WORD_GAP
};

class TimingClassifier {
public:
    TimingClassifier(int dotThreshold = 4, int dashThreshold = 12);
    void update(bool toneOn);
    Event getEvent();

private:
    int dotThreshold;
    int dashThreshold;
    int onCount;
    int offCount;
    bool previous;
    Event lastEvent;
};