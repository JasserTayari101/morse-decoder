#pragma once
#include <portaudio.h>
#include <vector>
#include <atomic>

class AudioCapture {
public:
	AudioCapture(int sampleRate = 44100, int framesPerBuffer = 512);
	~AudioCapture();

	bool start();
	void stop();
	float getRMS();

private:
	static int audioCallback(
			const void* input,
			void* output,
			unsigned long frameCount,
			const PaStreamCallbackTimeInfo* timeInfo,
			PaStreamCallbackFlags statusFlag,
			void* userData
	);

	PaStream* stream;
	int sampleRate;
	int framesPerBuffer;

	std::vector<float> buffer;
	std::atomic<float> currentRMS;
	                                                                               
};