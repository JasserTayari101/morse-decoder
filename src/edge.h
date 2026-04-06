#pragma once

class EdgeDetector {
public:
    EdgeDetector();
    void receive(bool toneOn);
    bool risingEdge();
    bool fallingEdge();

private:
    bool previous;
    bool current;
};