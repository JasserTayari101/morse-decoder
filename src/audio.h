#pragma once
#include <portaudio.h>
#include <vector>
#include <atomic>
#include <mutex>

class AudioCapture {
public:
	AudioCapture(int sampleRate = 44100, int framesPerBuffer = 512);
	~AudioCapture();

	bool start();
	void stop();
	float getRMS();

	std::vector<float> getSamples();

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

	std::atomic<float> currentRMS;
	
	std::vector<float> samplesBuffer;
	std::mutex sampleMutex;
	
	
};