#pragma once



class SignalProcessor {
public:
    SignalProcessor(float alpha=0.1f, float sensitivity=4);
    ~SignalProcessor();

    void receive(float rms);
    
    bool isToneOn();

private:
    float ema;  //Exponential Moving Average = alpha * newVal + (1-alpha) * ema
    float alpha;

    float sensitivity;

    float current_rms;

};