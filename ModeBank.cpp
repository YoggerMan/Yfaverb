#include "ModeBank.hpp"
#include <fstream>
#include <vector>
#include <string>
#include <iostream>



using namespace std;
using json = nlohmann::json;


void ModeBank::initializeModeBank(std::string_view jsonText){

    json modes;
    try
    {
        modes = json::parse(jsonText);
    }
    catch(const json::exception& e)
    {
        cout << e.what() << '\n';
        return;
    }
    
    if(!modes.contains("sampleRate") || !modes["sampleRate"].is_number()) return;
    if(!modes.contains("modes")) return;
    sampleRate = modes["sampleRate"];
    if(sampleRate <= 0){
        sampleRate = 0;
        return;
    }
    const auto& modeArray = modes.at("modes");
    modeBank.reserve(modeArray.size());
    double maxDecay = 0;
    for (const auto& modeData : modeArray){
        
        if(!modeData.contains("frequency") || !modeData["frequency"].is_number()) continue;
        float frequency = modeData["frequency"];
        if(!modeData.contains("magnitude") || !modeData["magnitude"].is_number()) continue;
        float magnitude = modeData["magnitude"];
        if(!modeData.contains("gmReal") || !modeData["gmReal"].is_number()) continue;
        float gmReal = modeData["gmReal"];
        if(!modeData.contains("gmImag") || !modeData["gmImag"].is_number()) continue;
        float gmImag = modeData["gmImag"];

        modeBank.emplace_back(frequency, magnitude, gmReal, gmImag);

        if(magnitude <1 && magnitude > 0) maxDecay = std::max(maxDecay, -3.0 / std::log10(magnitude));
    }
    numModes = (int) modeBank.size();
    tailLength = maxDecay / sampleRate;




}