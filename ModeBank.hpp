#pragma once
#include "Mode.hpp"
#include <vector>
#include <string_view>
#include "json.hpp"


class ModeBank{
    private:

        std::vector<Mode> modeBank;
        double sampleRate = 0;
        int numModes = 0;
        void initializeModeBank(std::string_view jsonText);
        double tailLength = 0;

    public:

        // jsonText is the contents of modes.json. The caller decides where it
        // comes from (a file on disk for the CLI, BinaryData for the plugin).
        explicit ModeBank(std::string_view jsonText){
            initializeModeBank(jsonText);
        }

        const std::vector<Mode>& getModes() {
            return modeBank;
        }

        double getSampleRate(){
            return sampleRate;
        }

        int getNumModes(){
            return numModes;
        }

        double getModeBankTailLength() const{
            return tailLength;
        }
        
        


};