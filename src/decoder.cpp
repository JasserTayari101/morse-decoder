#include "decoder.h"
#include <iostream>

Decoder::Decoder() {
    morseTable = {
        {".-",   'A'}, {"-...", 'B'}, {"-.-.", 'C'},
        {"-..",  'D'}, {".",    'E'}, {"..-.", 'F'},
        {"--.",  'G'}, {"....", 'H'}, {"..",   'I'},
        {".---", 'J'}, {"-.-",  'K'}, {".-..", 'L'},
        {"--",   'M'}, {"-.",   'N'}, {"---",  'O'},
        {".--.", 'P'}, {"--.-", 'Q'}, {".-.",  'R'},
        {"...",  'S'}, {"-",    'T'}, {"..-",  'U'},
        {"...-", 'V'}, {".--",  'W'}, {"-..-", 'X'},
        {"-.--", 'Y'}, {"--..", 'Z'},
        {"-----",'0'}, {".----",'1'}, {"..---",'2'},
        {"...--",'3'}, {"....-",'4'}, {".....",'5'},
        {"-....",'6'}, {"--...",'7'}, {"---..",'8'},
        {"----.",'9'}
    };
}

void Decoder::receive(Event e) {
    switch(e) {
        case Event::DOT:
            accPattern += ".";
            break;
        case Event::DASH:
            accPattern += "-";
            break;
        case Event::LETTER_GAP:
        case Event::WORD_GAP: {
            if (!accPattern.empty()) {
                auto it = morseTable.find(accPattern);
                if (it != morseTable.end())
                    std::cout << it->second;
                else
                    std::cout << "?";
                accPattern.clear();
            }
            if (e == Event::WORD_GAP)
                std::cout << " ";
            std::cout << std::flush;
            break;
        }
        default:
            break;
    }
}