#include "audio.h"
#include <cmath>
#include <iostream>

AudioCapture::AudioCapture(int sampleRate, int framesPerBuffer)
	: stream(nullptr),
	  sampleRate(sampleRate),
	  framesPerBuffer(framesPerBuffer),
	  currentRMS(0.0f),
	  samplesBuffer(framesPerBuffer,0.0f)
	  {}

AudioCapture::~AudioCapture() {
	stop();
	Pa_Terminate();
}

bool AudioCapture::start() {
	PaError err = Pa_Initialize();
	if (err != paNoError) {
		std::cerr << "PortAudio error: " << Pa_GetErrorText(err) << std::endl;
		return false;
	}

	err = Pa_OpenDefaultStream(		//gets default mic
			&stream,
			1, // Input channels
			0, // Output channels
			paFloat32, // Sample format
			sampleRate,
			framesPerBuffer,
			audioCallback,
			this
	);
	if (err != paNoError) {
		std::cerr << "PortAudio error: " << Pa_GetErrorText(err) << std::endl;
		return false;
	}

	err = Pa_StartStream(stream); //audio starts flowing
	if (err != paNoError) {
		std::cerr << "PortAudio error: " << Pa_GetErrorText(err) << std::endl;
		return false;
	}

	return true;
}

void AudioCapture::stop(){
	if(stream){
		Pa_StartStream(stream);
		Pa_CloseStream(stream);
		stream = nullptr;
	}
}

float AudioCapture::getRMS(){
	return currentRMS.load();
}

int AudioCapture::audioCallback(
	const void* input,
	void* output,
	unsigned long frameCount,
	const PaStreamCallbackTimeInfo* timeInfo,
	PaStreamCallbackFlags statusFlag,
	void* userData){
	
	AudioCapture* self = static_cast<AudioCapture*>(userData);
    const float* samples = static_cast<const float*>(input);

	std::lock_guard<std::mutex> lock(self->sampleMutex); //automatic (un)lock from main thread to write to buffer
	std::copy(samples, samples+frameCount, self->samplesBuffer.begin()); //copy to buffer
  
	float sum = 0.0f;
    for (unsigned long i = 0; i < frameCount; i++) {
        sum += samples[i] * samples[i];
    }

    float rms = std::sqrt(sum / frameCount);
    self->currentRMS.store(rms);

    return paContinue;
	
}


std::vector<float> AudioCapture::getSamples(){
    std::lock_guard<std::mutex> lock(sampleMutex);

	return samplesBuffer;
}
