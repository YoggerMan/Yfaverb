// Tests for ModeBank's JSON loading. Every malformed case here used to crash
// (or silently break) the plugin at some point; these keep them fixed.
//
// Run:  cmake --build build --target YfaverbTests && ctest --test-dir build

#include "ModeBank.hpp"
#include <cmath>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

static int failures = 0;

static void check (bool condition, const std::string& name, const std::string& detail)
{
    std::cout << (condition ? "  PASS  " : "  FAIL  ") << name;
    if (! condition) std::cout << "  (" << detail << ")";
    std::cout << '\n';
    if (! condition) ++failures;
}

// Builds a ModeBank from jsonText and checks that it loads without throwing,
// that numModes agrees with the vector, and that it holds expectedModes modes.
static void expectModes (const std::string& name, const std::string& jsonText, size_t expectedModes)
{
    try
    {
        ModeBank bank { jsonText };
        const size_t actual = bank.getModes().size();
        check (actual == expectedModes && (size_t) bank.getNumModes() == actual && std::isfinite (bank.getModeBankTailLength()),
               name,
               "modes=" + std::to_string (actual) + " numModes=" + std::to_string (bank.getNumModes())
                   + " tail=" + std::to_string (bank.getModeBankTailLength()));
    }
    catch (const std::exception& e)
    {
        check (false, name, std::string ("threw: ") + e.what());
    }
}

int main()
{
    std::cout << "Malformed input -> empty bank, no throw\n";
    expectModes ("invalid JSON",            "{ not json", 0);
    expectModes ("top level is an array",   R"([1,2,3])", 0);
    expectModes ("no sampleRate",           R"({"modes":[{"frequency":100,"magnitude":0.999,"gmReal":1,"gmImag":0}]})", 0);
    expectModes ("sampleRate = 0",          R"({"sampleRate":0,"modes":[{"frequency":100,"magnitude":0.999,"gmReal":1,"gmImag":0}]})", 0);
    expectModes ("sampleRate is a string",  R"({"sampleRate":"48000","modes":[{"frequency":100,"magnitude":0.999,"gmReal":1,"gmImag":0}]})", 0);
    expectModes ("no modes key",            R"({"sampleRate":48000})", 0);
    expectModes ("modes is a number",       R"({"sampleRate":48000,"modes":5})", 0);

    std::cout << "Bad individual modes -> skipped, others kept\n";
    expectModes ("mode missing frequency",  R"({"sampleRate":48000,"modes":[{"magnitude":0.9999,"gmReal":1,"gmImag":0}]})", 0);
    expectModes ("mode missing magnitude",  R"({"sampleRate":48000,"modes":[{"frequency":100,"gmReal":1,"gmImag":0}]})", 0);
    expectModes ("magnitude is a string",   R"({"sampleRate":48000,"modes":[{"frequency":100,"magnitude":"x","gmReal":1,"gmImag":0}]})", 0);
    expectModes ("one bad mode among good", R"({"sampleRate":48000,"modes":[{"frequency":100,"magnitude":0.999,"gmReal":1,"gmImag":0},{"magnitude":0.5},{"frequency":200,"magnitude":0.99,"gmReal":1,"gmImag":0}]})", 2);

    std::cout << "Tail length\n";
    {
        ModeBank bank { R"({"sampleRate":48000,"modes":[{"frequency":100,"magnitude":0.999,"gmReal":1,"gmImag":0},{"frequency":200,"magnitude":0.99,"gmReal":1,"gmImag":0}]})" };
        // slowest mode's T60, ~0.1438 s. ModeBank stores magnitude as float, so round 0.999 the same way.
        const double expected = -3.0 / std::log10 ((double) 0.999f) / 48000.0;
        check (std::abs (bank.getModeBankTailLength() - expected) < 1e-6,
               "T60 of slowest mode",
               "got " + std::to_string (bank.getModeBankTailLength()) + " expected " + std::to_string (expected));
    }

    std::cout << "Real data\n";
    {
        std::ifstream file (MODES_JSON_PATH);
        std::string text { std::istreambuf_iterator<char> (file), {} };
        check (! text.empty(), "modes.json readable", MODES_JSON_PATH);

        ModeBank bank { text };
        check (bank.getNumModes() > 0 && (size_t) bank.getNumModes() == bank.getModes().size(),
               "modes.json loads every mode",
               "numModes=" + std::to_string (bank.getNumModes()) + " vector=" + std::to_string (bank.getModes().size()));
        check (bank.getModeBankTailLength() > 0 && std::isfinite (bank.getModeBankTailLength()),
               "modes.json has a finite tail",
               "tail=" + std::to_string (bank.getModeBankTailLength()));
    }

    std::cout << (failures == 0 ? "\nAll tests passed\n" : "\n" + std::to_string (failures) + " test(s) FAILED\n");
    return failures == 0 ? 0 : 1;
}
