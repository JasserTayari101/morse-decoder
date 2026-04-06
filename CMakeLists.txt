cmake_minimum_required(VERSION 3.15)
project(morse_decoder)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PORTAUDIO REQUIRED portaudio-2.0)

add_executable(morse_decoder
	src/main.cpp
	src/audio.cpp
	src/signal.cpp
	src/timing.cpp
	src/decoder.cpp
	src/fft.cpp
)

target_include_directories(morse_decoder PRIVATE
	include
	${PORTAUDIO_INCLUDE_DIRS}
)

target_link_libraries(morse_decoder PRIVATE
	${PORTAUDIO_LIBRARIES}
	fftw3
)
