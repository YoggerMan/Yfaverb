#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <random>
#include <algorithm>
#include <iterator>
#include "ModeBank.hpp"
#include "ModalReverbEngine.hpp"
#include "AudioFile.h"


using namespace std;

int main(int argc, char* argv[]){

    AudioFile<float> inputIR;
    inputIR.load("/Users/christossiantsis/Desktop/DSP/Yfaverb/K217-ir.wav");
    int numInputSamples = inputIR.getNumSamplesPerChannel();
    cout << numInputSamples << '\n';

    std::vector<float> testIr(numInputSamples, 0.0f);
    testIr[0] = 1;

    std::vector<float> outputBufferLeft(numInputSamples, 0.0f);
    std::vector<float> outputBufferRight(numInputSamples, 0.0f);

    cout << "running";

    std::ifstream modesFile("/Users/christossiantsis/Desktop/DSP/Yfaverb/modes.json");
    std::string modesText { std::istreambuf_iterator<char>(modesFile), {} };
    ModeBank modeBank { modesText };
    ModalReverbEngine engine = ModalReverbEngine(modeBank);
    int samplesRemaining = numInputSamples;
    engine.prepare(44100, 512);
    int i = 0;
    while(i< numInputSamples){
        if(samplesRemaining < 512){
            engine.process(&testIr[i], samplesRemaining, &outputBufferLeft[i], &outputBufferRight[i]);
            i += samplesRemaining;
            break;
        }
        engine.process(&testIr[i], 512, &outputBufferLeft[i], &outputBufferRight[i]);
        i += 512;
        samplesRemaining -= 512;
    }

    AudioFile<float> outputFile;
    outputFile.setAudioBufferSize(2,numInputSamples);
    outputFile.setNumChannels(2);
    outputFile.setBitDepth(24);
    outputFile.setSampleRate(48000);
    AudioFile<float>::AudioBuffer buffer;
    buffer[0] = outputBufferLeft;
    buffer[1] = outputBufferRight; 
    outputFile.setAudioBuffer(buffer);
    outputFile.save("/Users/christossiantsis/Desktop/DSP/Yfaverb/out.wav"); 
    
    


}
