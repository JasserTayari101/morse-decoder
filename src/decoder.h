#pragma once
#include "timing.h"
#include <string>
#include <unordered_map>

class Decoder {
public:
    Decoder();
    void receive(Event e);

private:
    std::string accPattern;
    std::unordered_map<std::string, char> morseTable;
};