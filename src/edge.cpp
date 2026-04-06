#include "edge.h"

EdgeDetector::EdgeDetector()
    : previous(false), current(false)
{}

void EdgeDetector::receive(bool toneOn) {
    previous = current;
    current = toneOn;
}

bool EdgeDetector::risingEdge() {
    return current && !previous;
}

bool EdgeDetector::fallingEdge() {
    return !current && previous;
}